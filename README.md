# EcoLoop

Proyecto desarrollado para InnovaTecNM 2026. EcoLoop es un sistema de gestion inteligente de reciclaje para municipios: contenedores con sensores IoT, optimizacion de rutas de recoleccion y una aplicacion ciudadana con sistema de puntos por reciclar.

Este repositorio funciona como repositorio de evidencias del proyecto: reune el prototipo de interfaz (con datos simulados), el sketch tecnico 3D, el pitch interactivo y el material grafico de soporte.

## Ver el proyecto

Abre el archivo `index.html`. Es un hub central que enlaza a todas las evidencias del proyecto (prototipo, sketch 3D, pitch y material grafico).

Si el repositorio tiene GitHub Pages activado, el proyecto tambien se puede ver en linea en:

`https://itcclubcima.github.io/EcoLoop/`


## Estructura del proyecto

```
EcoLoop/
├── index.html                          Hub principal, repositorio de evidencias
├── README.md                           Este archivo
├── .gitignore
├── paginas/
│   ├── prototipo-dashboard.html        Dashboard municipal + app ciudadana
│   ├── prototipo-3d.html               Sketch tecnico 3D, fases del proyecto
│   └── pitch-interactivo.html          Pitch interactivo del proyecto
├── wokwi/
│   └── ecosensor/                      Simulacion del bote inteligente (ESP32) en Wokwi
│       ├── sketch.ino                  Programa del ESP32
│       ├── diagram.json                Circuito
│       ├── libraries.txt               Librerias
│       └── README.md                   Como abrirlo y guion de demostracion
└── recursos/
    └── imagenes/
        ├── arquitectura-hardware.png   Diagrama de arquitectura de hardware
        └── infografia-general.png      Infografia general del proyecto
```

## Componentes

| Archivo | Descripcion |
|---|---|
| paginas/prototipo-dashboard.html | Prototipo de alta fidelidad. Panel municipal (mapa de contenedores, rutas, reportes) y vista ciudadana (puntos, historial de reciclaje). |
| paginas/prototipo-3d.html | Sketch tecnico en 3D que muestra las fases del proyecto. |
| paginas/pitch-interactivo.html | Presentacion interactiva del proyecto: bote inteligente 3D, mapeo de rutas y sistema de puntos. |
| wokwi/ecosensor/ | Simulacion del EcoSensor en Wokwi: el ESP32 mide el llenado, detecta la tapa, valida depositos (antifraude) y envia el estado por MQTT. Ver su README. |
| recursos/imagenes/arquitectura-hardware.png | Diagrama de la arquitectura de hardware del contenedor inteligente. |
| recursos/imagenes/infografia-general.png | Infografia general que resume el proyecto (generada con apoyo de IA, NotebookLM). |

## Como verlo localmente

No requiere instalacion ni dependencias, es HTML puro.

1. Clonar el repositorio:

```bash
git clone https://github.com/ItcClubCima/EcoLoop.git
cd EcoLoop
```

2. Abrir `index.html` en el navegador (doble clic, o clic derecho, Abrir con navegador).

## Notas tecnicas

- Las imagenes fueron optimizadas y comprimidas para reducir el peso del repositorio sin perder calidad visual.
- Los nombres de archivos y carpetas usan minusculas y guiones (kebab-case) para evitar problemas de compatibilidad entre sistemas operativos y en URLs.
- Todos los enlaces internos son relativos, por lo que el proyecto funciona igual en local, en GitHub Pages o en cualquier hosting estatico.

## Demo en vivo (Wokwi + dashboard)

El dashboard municipal se conecta por MQTT (`wss://broker.hivemq.com:8884/mqtt`) al EcoSensor simulado en Wokwi. El contenedor EL-001 muestra datos reales del simulador y la ruta optimizada se recalcula con cada dato nuevo:

- Solo visita contenedores con 60% o mas de llenado.
- Distancias reales por calle (respetando sentidos de circulacion) con OSRM sobre OpenStreetMap. Si OSRM no responde, usa linea recta x 1.3.
- Orden de paradas: busqueda exacta (todas las combinaciones, con poda) cuando hay 8 contenedores o menos, lo que garantiza la ruta mas corta; con mas contenedores, vecino mas cercano + mejora 2-opt. Sale y regresa a la base.
- La ruta se dibuja siguiendo las calles y un camion animado la recorre (simulacion visual).
- Mapa vectorial con MapLibre GL. Estilos "Calles" y "Oscuro" de Stadia Maps (Alidade Smooth, minimalista tipo apps de movilidad); "Detallado" de OpenFreeMap; "Satelital" de Esri. Si Stadia no autoriza el origen, el mapa cambia solo a OpenFreeMap.

### Configurar Stadia Maps (plan gratuito, sin tarjeta)

Stadia usa autenticacion por dominio, asi que no hay ninguna clave en el codigo:

1. Crear una cuenta gratuita en https://client.stadiamaps.com/
2. En "Manage Properties" crear una propiedad y, en "Authentication Configuration", agregar el dominio `itcclubcima.github.io`.
3. Para verlo en la computadora, servir la carpeta en localhost (Stadia no acepta archivos abiertos con doble clic):

```bash
cd EcoLoop
python -m http.server 8000
# abrir http://localhost:8000/paginas/prototipo-dashboard.html
```

Si el dashboard se abre con doble clic, funciona igual pero con el mapa de respaldo (OpenFreeMap).
- Supuestos: 0.4 L de diesel por km del camion recolector, 2.68 kg de CO2 por litro y ubicacion de la base de recoleccion.

Los otros 5 contenedores del mapa son simulados. Simulacion lista para correr: https://wokwi.com/projects/482332722512876545 · Guia completa en `wokwi/ecosensor/README.md`.

## Fuentes

1. SEMARNAT (2020). Diagnostico Basico para la Gestion Integral de los Residuos (DBGIR) 2020. 120,128 t/dia de residuos solidos urbanos (aprox. 44 millones t/año); 46.42% organico aprovechable, 31.56% potencialmente reciclable.
2. PLoS ONE (2024). Piloto de contenedores IoT con rutas dinamicas en Lahore, Pakistan: -29% de combustible y emisiones, +32% de eficiencia de ruta.
3. ISPRS Archives XLVIII-G (2025). Dubai: -19.1% de CO2 solo con optimizacion de rutas (preliminar).
4. Kuzhin et al. (2024). Optimizacion de rutas basada en datos: -25% de distancia, -10% de combustible.
5. LGPGIR, Ley General de Cambio Climatico y Agenda 2030 de la ONU (ODS 11, 12 y 13).

Supuestos: los datos del dashboard y de la app son simulados para la demostracion. El ahorro esperado de EcoLoop se toma del rango de los estudios 2 a 4 (10 a 30% de combustible). Costo de hardware por unidad: $1,400 MXN.

## Autores

Equipo EcoLoop, ITC Club CIMA.

## Estado

Prototipo de interfaz con datos simulados, InnovaTecNM 2026. Siguiente paso: simulacion del hardware (ESP32) en Wokwi conectada al dashboard.
