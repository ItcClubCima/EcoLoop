# EcoSensor: simulación en Wokwi

Simulación del bote inteligente de EcoLoop en [Wokwi](https://wokwi.com), un simulador de electrónica que corre en el navegador. El ESP32 ejecuta el **mismo programa** que llevaría el bote real.

**Proyecto en Wokwi, listo para correr:** <https://wokwi.com/projects/482332722512876545> (abre el enlace y presiona ▶).

## Archivos

| Archivo | Qué es |
|---|---|
| `sketch.ino` | Programa del ESP32 (Arduino / C++) |
| `diagram.json` | El circuito: componentes y cableado |
| `libraries.txt` | Librerías que Wokwi instala solo |

## Cómo armarlo desde cero en Wokwi

1. Entra a <https://wokwi.com>, inicia sesión y crea un proyecto nuevo de **ESP32** (plantilla "ESP32").
2. En la pestaña `sketch.ino`, borra todo y pega el contenido de `sketch.ino`.
3. En la pestaña `diagram.json`, borra todo y pega el contenido de `diagram.json`.
4. Crea el archivo de librerías: flecha junto a las pestañas → **New file…** → `libraries.txt`, y pega su contenido.
5. Presiona **▶ (Start the simulation)** y guarda con **Save**. Wokwi te da un link para compartir con tu profesor.

## Qué representa cada componente

| En la simulación | En el bote real | Pin ESP32 |
|---|---|---|
| Sensor HC-SR04 | Sensor HC-SR04 (nivel de llenado) | TRIG 5, ECHO 18 |
| Interruptor deslizable "Tapa" | Reed switch KY-025 + imán en la tapa | 4 |
| Botón azul "NFC" | Lector NFC PN532 (el ciudadano acerca su tarjeta) | 19 |
| Potenciómetro "Batería" | Voltaje de la batería LiPo 2500 mAh | 34 |
| Pantalla OLED 0.96" | Pantalla OLED 0.96" | SDA 21, SCL 22 |
| LEDs verde / amarillo / rojo | Indicador de estado | 25 / 26 / 27 |
| Buzzer | Buzzer de alerta | 13 |
| WiFi + MQTT | Módulo LoRa 433 MHz → gateway → servidor | — |

## Reglas del programa

- **Llenado** = qué tan cerca está la basura del sensor. El contenedor mide 100 cm: a 100 cm o más = 0%, a 10 cm = 100%.
- **Semáforo:** verde < 40%, amarillo 40–79%, rojo ≥ 80% (alerta de recolección con 3 pitidos).
- **Batería:** alerta al llegar al 20% o menos.
- **Puntos con antifraude:**
  1. El ciudadano escanea su tarjeta (botón NFC). Tiene 30 s para abrir la tapa.
  2. Abre la tapa, deposita y la cierra.
  3. Al cerrar, el sensor vuelve a medir. **Solo si el nivel subió** se dan +15 pts. Si no subió, son 0 pts (abrir y cerrar sin tirar nada no cuenta).
  4. Máximo 10 depósitos con puntos por día. Si el contenedor está al 95% o más, ya no acepta depósitos.
- Cada 5 s envía el estado en formato JSON por MQTT al tema `ecoloop-itc/cuautla/contenedores/EL-001/estado`. Los depósitos válidos se envían a `.../EL-001/depositos`. El dashboard municipal se conecta a estos temas en el paso 3.

## Guion de demostración (2–3 minutos)

1. **Arranque:** inicia la simulación. La OLED muestra "EcoLoop", luego el nivel (≈11%), LED verde. En la esquina aparece `MQ` cuando ya está conectado a internet.
2. **Llenado:** haz clic en el sensor HC-SR04 y baja la distancia a 50 cm → el nivel sube a ≈56% y se enciende el LED amarillo.
3. **Depósito válido:** presiona el botón **NFC** → "USR-0001: abre la tapa". Mueve el interruptor **Tapa** (ABIERTA). Baja la distancia del sensor a 40 cm (simula la basura que cayó). Regresa el interruptor (cerrada) → "+15 pts!".
4. **Intento de fraude:** presiona **NFC**, abre y cierra la tapa **sin** cambiar la distancia → "Sin residuo: 0 pts". En el Serial Monitor aparece "posible fraude".
5. **Alerta de recolección:** baja la distancia a 15 cm → nivel ≥ 80%, LED rojo, 3 pitidos y "ALERTA: recolectar!".
6. **Batería baja:** gira el potenciómetro al mínimo → "Bateria baja".
7. Muestra el **Serial Monitor** abajo: ahí se ven los mensajes JSON que recibe el dashboard.

> Si al iniciar la pantalla dice "Tapa ABIERTA", mueve el interruptor una vez: esa es la posición de cerrada.

## Verlo en el dashboard municipal

1. Abre `paginas/prototipo-dashboard.html` (o el sitio en GitHub Pages) **mientras la simulación de Wokwi está corriendo**.
2. La tarjeta del sensor, arriba del panel, pasa de "Esperando al sensor" a **"En vivo"** (punto verde). El contenedor de *Av. Emiliano Zapata #789* aparece en el mapa con un anillo verde.
3. Cambia la distancia del HC-SR04 en Wokwi: en unos 5 s cambia el contenedor en el mapa y **la ruta optimizada se recalcula sola** (km, litros de diésel y CO₂). Si entra o sale de la ruta, aparece el aviso "Ruta recalculada".
4. Pulsa **Iniciar recorrido**: el camión sale de la base, se detiene en cada parada ("Recolectando…") y deja el contenedor en 0 %. Con el botón de navegación (a la derecha) la cámara sigue al camión en 3D. Cuando vacíe el contenedor en vivo, sube la distancia del sensor a 90 cm en Wokwi para reflejarlo.
5. Haz un depósito válido (NFC → abrir → bajar distancia → cerrar): aparece el aviso "+15 puntos" y suben los puntos en la vista *Ciudadano*.

Tip para la presentación: pon Wokwi y el dashboard lado a lado en la pantalla.

## Diferencias con el bote real (para explicarlas si preguntan)

- **LoRa → WiFi:** Wokwi no simula LoRa. El formato de los datos es el mismo; solo cambia el medio de transmisión.
- **Frecuencia de medición:** en la demo mide cada 2 s. El bote real mide cada 15 min y entre mediciones duerme (*deep sleep*, consumo de microamperes), lo que permite los 25–30 días de batería. La apertura de la tapa lo despierta.
- **Divisor de voltaje:** en el circuito real, la señal ECHO del HC-SR04 (5 V) pasa por un divisor de voltaje para no dañar el ESP32 (3.3 V). En el simulador no hace falta.
- **Broker MQTT:** para la demo se usa el broker público `broker.hivemq.com`. En producción sería un servidor propio con usuario y contraseña.
