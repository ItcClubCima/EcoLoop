/*
  =====================================================================
  EcoLoop — Firmware del EcoSensor (simulación en Wokwi)
  InnovaTecNM 2026 · Equipo EcoLoop, ITC Club CIMA
  =====================================================================

  Qué hace:
    1. Mide el nivel de llenado del contenedor con un sensor ultrasónico
       HC-SR04 (mediana de 5 lecturas para filtrar ruido).
    2. Detecta cada apertura de la tapa (en el bote real: reed switch;
       en la simulación: interruptor deslizable).
    3. Muestra el estado en una pantalla OLED y en 3 LEDs tipo semáforo.
    4. Lanza una alerta (buzzer + mensaje) al superar el 80% de llenado
       y cuando la batería baja del 20%.
    5. Sistema de puntos con antifraude: el ciudadano escanea su tarjeta
       (en la simulación: botón «NFC»), abre la tapa, deposita y cierra.
       Solo gana puntos si el nivel del contenedor realmente subió.
       Máximo 10 depósitos con puntos por día.
    6. Envía el estado por MQTT (JSON) para que el dashboard municipal
       lo muestre en tiempo real.

  Diferencias simulación ↔ bote real:
    - LoRa 433 MHz  → WiFi + MQTT (Wokwi no simula LoRa).
    - Reed KY-025   → interruptor deslizable «Tapa».
    - Lector PN532  → botón «NFC» (simula acercar la tarjeta).
    - Batería LiPo  → potenciómetro (simula el voltaje de la batería).
    - Mide cada 2 s para la demo; el bote real mide cada 15 min y
      duerme en deep sleep entre mediciones (despierta al abrir la tapa).
*/

#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ───────────────────────── Identidad del contenedor ─────────────────────────
const char* ID_CONTENEDOR = "EL-001";
const char* DIRECCION     = "Av. Emiliano Zapata #789";
const float LATITUD       = 18.8098;
const float LONGITUD      = -98.9560;

// ───────────────────────── Red (WiFi + MQTT) ─────────────────────────
const char*    WIFI_SSID  = "Wokwi-GUEST";   // red de internet de Wokwi
const char*    WIFI_PASS  = "";
const char*    MQTT_HOST  = "broker.hivemq.com";  // broker público de pruebas
const uint16_t MQTT_PORT  = 1883;
const char*    TOPIC_BASE = "ecoloop-itc/cuautla/contenedores/";

// ───────────────────────── Pines ─────────────────────────
const int PIN_TRIG    = 5;
const int PIN_ECHO    = 18;
const int PIN_TAPA    = 4;    // LOW = tapa abierta
const int PIN_NFC     = 19;   // LOW = tarjeta escaneada
const int PIN_LED_V   = 25;   // verde
const int PIN_LED_A   = 26;   // amarillo
const int PIN_LED_R   = 27;   // rojo
const int PIN_BUZZER  = 13;
const int PIN_BATERIA = 34;   // entrada analógica

// ───────────────────────── Parámetros del contenedor ─────────────────────────
const float PROFUNDIDAD_CM = 100.0;  // distancia sensor → fondo (contenedor vacío)
const float DIST_LLENO_CM  = 10.0;   // distancia cuando se considera 100% lleno
const int   UMBRAL_MEDIO   = 40;     // % a partir del cual está "medio"
const int   UMBRAL_LLENO   = 80;     // % a partir del cual se pide recolección
const int   UMBRAL_BATERIA = 20;     // % de batería para alerta

// ───────────────────────── Tiempos ─────────────────────────
const unsigned long INTERVALO_MEDICION_MS    = 2000;   // demo (real: 15 min)
const unsigned long INTERVALO_PUBLICACION_MS = 5000;
const unsigned long INTERVALO_PANTALLA_MS    = 250;
const unsigned long VENTANA_DEPOSITO_MS      = 30000;  // tiempo para depositar tras escanear
const unsigned long REINTENTO_MQTT_MS        = 5000;

// ───────────────────────── Sistema de puntos ─────────────────────────
const char* USUARIO_DEMO         = "USR-0001";
const int   PUNTOS_POR_DEPOSITO  = 15;
const int   MAX_DEPOSITOS_DIA    = 10;
const int   AUMENTO_MINIMO_PCT   = 1;   // el nivel debe subir al menos esto
const int   LLENADO_RECHAZO      = 95;  // con este nivel ya no se aceptan depósitos

// ───────────────────────── Objetos ─────────────────────────
Adafruit_SSD1306 pantalla(128, 64, &Wire, -1);
WiFiClient wifiCliente;
PubSubClient mqtt(wifiCliente);

// ───────────────────────── Estado ─────────────────────────
enum Nivel { NIVEL_OK, NIVEL_MEDIO, NIVEL_LLENO };
enum Deposito { DEP_INACTIVO, DEP_ESPERANDO_APERTURA, DEP_TAPA_ABIERTA };

float    distanciaCm   = PROFUNDIDAD_CM;
int      llenado       = 0;
int      bateria       = 100;
bool     tapaAbierta   = false;
unsigned long aperturas = 0;
Nivel    nivel         = NIVEL_OK;
bool     alertaLlenado = false;
bool     alertaBateria = false;

Deposito estadoDeposito  = DEP_INACTIVO;
unsigned long inicioSesion = 0;
int      nivelAlEscanear = 0;
int      depositosHoy    = 0;
long     puntosUsuario   = 0;

String   mensaje = "Escanea tu tarjeta";
unsigned long mensajeHasta = 0;   // 0 = mensaje permanente

unsigned long ultimaMedicion = 0, ultimaPublicacion = 0, ultimaPantalla = 0, ultimoIntentoMqtt = 0;
bool nfcAnterior = HIGH;
unsigned long ultimoCambioNfc = 0;

// ───────────────────────── Declaraciones (prototipos) ─────────────────────────
void pitido(int veces, int frecuencia = 2000, int duracionMs = 120);
void mostrarMensaje(const String& texto, unsigned long duracionMs = 4000);
String mensajeBase();
const char* nombreNivel(Nivel n);
void publicarEstado();
void publicarDeposito(int aumento);

// ═════════════════════════ Utilidades ═════════════════════════

void pitido(int veces, int frecuencia, int duracionMs) {
  for (int i = 0; i < veces; i++) {
    tone(PIN_BUZZER, frecuencia, duracionMs);
    delay(duracionMs + 80);
  }
}

void mostrarMensaje(const String& texto, unsigned long duracionMs) {
  mensaje = texto;
  mensajeHasta = duracionMs ? millis() + duracionMs : 0;
  Serial.println("[MSG] " + texto);
}

// Mensaje que se muestra cuando no hay uno temporal, según la etapa del depósito.
String mensajeBase() {
  switch (estadoDeposito) {
    case DEP_ESPERANDO_APERTURA: return String(USUARIO_DEMO) + ": abre la tapa";
    case DEP_TAPA_ABIERTA:       return "Deposita y cierra";
    default:                     return "Escanea tu tarjeta";
  }
}

const char* nombreNivel(Nivel n) {
  switch (n) {
    case NIVEL_LLENO: return "lleno";
    case NIVEL_MEDIO: return "medio";
    default:          return "ok";
  }
}

// ═════════════════════════ Sensores ═════════════════════════

float medirDistanciaCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  unsigned long us = pulseIn(PIN_ECHO, HIGH, 30000UL);
  if (us == 0) return -1;          // sin eco
  return us / 58.0;                // µs → cm
}

// Mediana de 5 lecturas: descarta lecturas falsas por ruido o rebotes.
float medirDistanciaFiltrada() {
  float lecturas[5];
  int n = 0;
  for (int i = 0; i < 5; i++) {
    float d = medirDistanciaCm();
    if (d > 0) lecturas[n++] = d;
    delay(15);
  }
  if (n == 0) return distanciaCm;  // conserva el último valor válido
  for (int i = 1; i < n; i++) {    // ordenamiento por inserción
    float v = lecturas[i];
    int j = i - 1;
    while (j >= 0 && lecturas[j] > v) { lecturas[j + 1] = lecturas[j]; j--; }
    lecturas[j + 1] = v;
  }
  return lecturas[n / 2];
}

int calcularLlenado(float d) {
  float pct = (PROFUNDIDAD_CM - d) * 100.0 / (PROFUNDIDAD_CM - DIST_LLENO_CM);
  return constrain((int)round(pct), 0, 100);
}

int leerBateria() {
  // En el bote real: divisor de voltaje sobre la LiPo (3.0 V = 0%, 4.2 V = 100%).
  return map(analogRead(PIN_BATERIA), 0, 4095, 0, 100);
}

void medir() {
  distanciaCm = medirDistanciaFiltrada();
  llenado = calcularLlenado(distanciaCm);
  bateria = leerBateria();

  Nivel anterior = nivel;
  nivel = llenado >= UMBRAL_LLENO ? NIVEL_LLENO : (llenado >= UMBRAL_MEDIO ? NIVEL_MEDIO : NIVEL_OK);

  bool nuevaAlertaLlenado = nivel == NIVEL_LLENO;
  bool avisarLlenado = nuevaAlertaLlenado && !alertaLlenado;
  alertaLlenado = nuevaAlertaLlenado;
  if (avisarLlenado) {
    mostrarMensaje("ALERTA: recolectar!", 6000);
    pitido(3, 2500);
    publicarEstado();               // avisa al dashboard de inmediato
  }

  bool nuevaAlertaBateria = bateria <= UMBRAL_BATERIA;
  bool avisarBateria = nuevaAlertaBateria && !alertaBateria;
  alertaBateria = nuevaAlertaBateria;
  if (avisarBateria) {
    mostrarMensaje("Bateria baja: " + String(bateria) + "%", 6000);
    pitido(2, 800);
    publicarEstado();
  }

  if (nivel != anterior) {
    Serial.printf("[NIVEL] %s (%d%%)\n", nombreNivel(nivel), llenado);
  }
}

void actualizarLeds() {
  digitalWrite(PIN_LED_V, nivel == NIVEL_OK);
  digitalWrite(PIN_LED_A, nivel == NIVEL_MEDIO);
  digitalWrite(PIN_LED_R, nivel == NIVEL_LLENO);
}

// ═════════════════════════ Sistema de puntos (antifraude) ═════════════════════════

void alEscanearTarjeta() {
  if (estadoDeposito != DEP_INACTIVO) {
    mostrarMensaje("Sesion ya activa");
    return;
  }
  if (depositosHoy >= MAX_DEPOSITOS_DIA) {
    mostrarMensaje("Limite diario alcanzado");
    pitido(1, 600, 300);
    return;
  }
  medir();
  if (llenado >= LLENADO_RECHAZO) {
    mostrarMensaje("Contenedor lleno. Usa otro");
    pitido(1, 600, 300);
    return;
  }
  nivelAlEscanear = llenado;
  inicioSesion = millis();
  estadoDeposito = DEP_ESPERANDO_APERTURA;
  mostrarMensaje(String(USUARIO_DEMO) + ": abre la tapa", 0);
  pitido(1, 2200, 80);
  Serial.printf("[DEPOSITO] Sesion iniciada, nivel inicial %d%%\n", nivelAlEscanear);
}

void validarDeposito() {
  medir();  // medición fresca al cerrar la tapa
  int aumento = llenado - nivelAlEscanear;
  if (aumento >= AUMENTO_MINIMO_PCT) {
    depositosHoy++;
    puntosUsuario += PUNTOS_POR_DEPOSITO;
    mostrarMensaje("+" + String(PUNTOS_POR_DEPOSITO) + " pts! Total " + String(puntosUsuario), 6000);
    pitido(2, 2600, 90);
    Serial.printf("[DEPOSITO] Valido: +%d%% de nivel, +%d pts (total %ld, %d/%d hoy)\n",
                  aumento, PUNTOS_POR_DEPOSITO, puntosUsuario, depositosHoy, MAX_DEPOSITOS_DIA);
    publicarDeposito(aumento);
  } else {
    mostrarMensaje("Sin residuo: 0 pts", 6000);
    pitido(1, 600, 300);
    Serial.println("[DEPOSITO] Rechazado: el nivel no subio (posible fraude)");
  }
  estadoDeposito = DEP_INACTIVO;
}

void actualizarDeposito() {
  if (estadoDeposito == DEP_INACTIVO) return;

  if (millis() - inicioSesion > VENTANA_DEPOSITO_MS && estadoDeposito == DEP_ESPERANDO_APERTURA) {
    estadoDeposito = DEP_INACTIVO;
    mostrarMensaje("Tiempo agotado");
    return;
  }
  if (estadoDeposito == DEP_ESPERANDO_APERTURA && tapaAbierta) {
    estadoDeposito = DEP_TAPA_ABIERTA;
    mostrarMensaje("Deposita y cierra", 0);
  } else if (estadoDeposito == DEP_TAPA_ABIERTA && !tapaAbierta) {
    validarDeposito();
  }
}

// ═════════════════════════ Entradas ═════════════════════════

void leerEntradas() {
  bool abierta = digitalRead(PIN_TAPA) == LOW;
  if (abierta && !tapaAbierta) {
    aperturas++;
    Serial.printf("[TAPA] Abierta (apertura #%lu)\n", aperturas);
  } else if (!abierta && tapaAbierta) {
    Serial.println("[TAPA] Cerrada");
  }
  tapaAbierta = abierta;

  bool nfc = digitalRead(PIN_NFC);
  if (nfc != nfcAnterior && millis() - ultimoCambioNfc > 50) {  // antirrebote
    ultimoCambioNfc = millis();
    if (nfc == LOW) alEscanearTarjeta();
    nfcAnterior = nfc;
  }
}

// ═════════════════════════ Pantalla OLED ═════════════════════════

void dibujarPantalla() {
  pantalla.clearDisplay();
  pantalla.setTextColor(SSD1306_WHITE);
  pantalla.setTextSize(1);

  pantalla.setCursor(0, 0);
  pantalla.print("EcoLoop ");
  pantalla.print(ID_CONTENEDOR);
  pantalla.setCursor(104, 0);
  pantalla.print(mqtt.connected() ? "MQ" : (WiFi.status() == WL_CONNECTED ? "WF" : "--"));

  // Barra de llenado
  pantalla.drawRect(0, 11, 100, 10, SSD1306_WHITE);
  pantalla.fillRect(2, 13, llenado * 96 / 100, 6, SSD1306_WHITE);
  pantalla.setCursor(104, 12);
  pantalla.print(llenado);
  pantalla.print("%");

  pantalla.setCursor(0, 25);
  pantalla.print("Estado: ");
  pantalla.print(nivel == NIVEL_LLENO ? "RECOLECTAR" : (nivel == NIVEL_MEDIO ? "medio" : "ok"));

  pantalla.setCursor(0, 35);
  pantalla.print("Bat ");
  pantalla.print(bateria);
  pantalla.print("%  Tapa ");
  pantalla.print(tapaAbierta ? "ABIERTA" : "cerrada");

  pantalla.drawLine(0, 46, 127, 46, SSD1306_WHITE);
  pantalla.setCursor(0, 50);
  pantalla.print(mensaje.substring(0, 21));
  pantalla.display();
}

// ═════════════════════════ MQTT ═════════════════════════

void publicarEstado() {
  if (!mqtt.connected()) return;
  char json[400];
  snprintf(json, sizeof(json),
           "{\"id\":\"%s\",\"direccion\":\"%s\",\"lat\":%.4f,\"lng\":%.4f,"
           "\"llenado\":%d,\"distancia_cm\":%.1f,\"bateria\":%d,\"tapa\":\"%s\","
           "\"aperturas\":%lu,\"estado\":\"%s\",\"alerta_llenado\":%s,"
           "\"alerta_bateria\":%s,\"uptime_s\":%lu}",
           ID_CONTENEDOR, DIRECCION, LATITUD, LONGITUD,
           llenado, distanciaCm, bateria, tapaAbierta ? "abierta" : "cerrada",
           aperturas, nombreNivel(nivel), alertaLlenado ? "true" : "false",
           alertaBateria ? "true" : "false", millis() / 1000);
  String topic = String(TOPIC_BASE) + ID_CONTENEDOR + "/estado";
  mqtt.publish(topic.c_str(), json, true);  // retained: el dashboard ve el último estado al conectarse
  Serial.printf("[MQTT] %s %s\n", topic.c_str(), json);
}

void publicarDeposito(int aumento) {
  if (!mqtt.connected()) return;
  char json[200];
  snprintf(json, sizeof(json),
           "{\"contenedor\":\"%s\",\"usuario\":\"%s\",\"puntos\":%d,\"total\":%ld,"
           "\"aumento_pct\":%d,\"depositos_hoy\":%d}",
           ID_CONTENEDOR, USUARIO_DEMO, PUNTOS_POR_DEPOSITO, puntosUsuario,
           aumento, depositosHoy);
  String topic = String(TOPIC_BASE) + ID_CONTENEDOR + "/depositos";
  mqtt.publish(topic.c_str(), json);
  Serial.printf("[MQTT] %s %s\n", topic.c_str(), json);
}

void mantenerConexion() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (millis() - ultimoIntentoMqtt < REINTENTO_MQTT_MS) return;
  ultimoIntentoMqtt = millis();
  String clientId = String("ecoloop-") + ID_CONTENEDOR + "-" + String((uint32_t)esp_random(), HEX);
  Serial.print("[MQTT] Conectando a ");
  Serial.println(MQTT_HOST);
  if (mqtt.connect(clientId.c_str())) {
    Serial.println("[MQTT] Conectado");
    publicarEstado();
  } else {
    Serial.printf("[MQTT] Fallo (codigo %d), reintento en 5 s\n", mqtt.state());
  }
}

// ═════════════════════════ Programa principal ═════════════════════════

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== EcoLoop EcoSensor — simulacion Wokwi ===");

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_TAPA, INPUT_PULLUP);
  pinMode(PIN_NFC, INPUT_PULLUP);
  pinMode(PIN_LED_V, OUTPUT);
  pinMode(PIN_LED_A, OUTPUT);
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  if (!pantalla.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("[ERROR] No se encontro la pantalla OLED");
  }
  pantalla.clearDisplay();
  pantalla.setTextColor(SSD1306_WHITE);
  pantalla.setTextSize(2);
  pantalla.setCursor(16, 20);
  pantalla.print("EcoLoop");
  pantalla.display();

  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);   // canal 6: conexión rápida en Wokwi
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(512);

  tapaAbierta = digitalRead(PIN_TAPA) == LOW;
  medir();
  actualizarLeds();
  delay(800);
}

void loop() {
  unsigned long ahora = millis();

  leerEntradas();
  actualizarDeposito();

  if (ahora - ultimaMedicion >= INTERVALO_MEDICION_MS) {
    ultimaMedicion = ahora;
    medir();
    actualizarLeds();
  }

  mantenerConexion();
  mqtt.loop();

  if (ahora - ultimaPublicacion >= INTERVALO_PUBLICACION_MS) {
    ultimaPublicacion = ahora;
    publicarEstado();
  }

  if (mensajeHasta && ahora > mensajeHasta) {
    mostrarMensaje(mensajeBase(), 0);
  }

  if (ahora - ultimaPantalla >= INTERVALO_PANTALLA_MS) {
    ultimaPantalla = ahora;
    dibujarPantalla();
  }
}
