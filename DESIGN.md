# Diseño de EcoLoop

Lenguaje visual compartido por `index.html`, `paginas/prototipo-dashboard.html`, `paginas/laboratorio-rutas.html`, `paginas/pitch-interactivo.html` y `paginas/prototipo-3d.html`.

## Idea

El mapa es el producto. La sensación es la de una app de movilidad: superficies blancas flotando sobre un mapa claro, controles en negro tinta y **un solo acento verde** que significa "ahorro / hecho / en vivo". Inspirado en ese tipo de apps, sin copiar logos, nombres ni fuentes propietarias.

## Colors · color

| Token | Valor | Uso |
|---|---|---|
| `--ink` | `#0b0b0c` | Texto principal, botón primario, ruta pendiente, números de parada |
| `--ink-2` | `#3a3d43` | Texto secundario |
| `--ink-3` | `#656a73` | Metadatos, leyendas |
| `--line` | `#e8e9ec` | Separadores de 1 px |
| `--surface` / `-2` / `-3` | `#fff` / `#f3f4f6` / `#e9ebee` | Paneles, botones secundarios, rieles de barras |
| `--green-fill` | `#12b76a` | Acento **sin texto encima**: ruta recorrida, puntos de estado, barras, el camión |
| `--green` (`--green-strong`) | `#0a7f49` | Verde que **sí lleva texto** (blanco encima ≥ 4.5:1) y texto verde sobre blanco |
| `--green-soft` | `#e3f6ec` | Fondo de píldoras de ahorro |
| `--amber` | `#f2a51a` | Nivel 40–79 % (solo puntos/barras) |
| `--red` | `#e0352b` | Nivel ≥ 80 %, "Urgente" |
| `--blue` | `#2563eb` | Ubicación del ciudadano |

Regla: el texto blanco nunca va sobre `#12b76a` (2.6:1); usar `#0a7f49`.
Tema oscuro del dashboard: se activa con la capa "Oscuro" (`data-tema="oscuro"`), invierte tinta y superficies y aclara el verde de texto a `#3ddc8f`.

Umbrales (iguales al firmware): < 40 % verde · 40–79 % ámbar · ≥ 80 % rojo. La ruta solo visita ≥ 60 %.

## Typography · tipografía

- **Inter** (variable 400–800), `font-feature-settings: 'cv11'`, cifras con `tabular-nums`.
- Títulos en 800 con tracking negativo (−0.02 a −0.035 em). Cifras héroe 40–48 px en el panel; en el pitch la escala crece con la pantalla (`clamp`) para proyector.
- Íconos: **Material Symbols Rounded** (peso 500, relleno solo en estados activos o logros). Nada de emoji como íconos.

## Forma y profundidad

- Radios: 14 px botones y grupos, 16–18 px paneles y tarjetas, 22 px hoja inferior, píldoras 999 px.
- Sombra suave de dos capas (`--shadow`) para paneles flotantes y `--shadow-sm` para controles. Sin sombras duras desplazadas, sin vidrio, sin bordes de color a la izquierda, sin degradados decorativos.

## Components · componentes del dashboard

- **Panel** izquierdo de 400 px con margen de 16 px (≥ 900 px de ancho). Debajo de 900 px se vuelve **hoja inferior arrastrable** (150 px / 46 % / 86 %), sin marco de teléfono.
- **Control segmentado** Municipal / Ciudadano (tabs accesibles con flechas).
- **Tarjeta en vivo** del EcoSensor: punto de estado (verde con latido = en vivo, ámbar = sin señal), cifra grande, barra y metadatos.
- **Itinerario** de paradas con línea vertical; base cuadrada, paradas numeradas en círculo negro, hechas en verde con check, activa con latido.
- **Marcadores**: píldora blanca con indicador y %, roja si ≥ 80 %, verde con "Recolectando…" durante la parada, anillo verde si es el sensor en vivo.
- **Camión 3D** (`recursos/js/camion3d.js`, compartido): compactador de ~10 × 2.5 × 3.6 m hecho con piezas `fill-extrusion` (caja verde con costillas, techo, tolva, cabina negra con ventanas y parabrisas, torreta ámbar, espejos, llantas traseras dobles), recalculadas según posición y rumbo. La escala es **pareja en largo, ancho y alto** (≈ 6× real de cerca, hasta 22× al alejarse) para que nunca se aplaste. Sombra suave en el piso.
- **Ruta**: casing blanco + línea con `line-gradient` (verde recorrido → tinta pendiente). Ruta fija opcional en gris punteado.
- **Edificios 3D**: `fill-extrusion` sobre `openmaptiles/building` (7 m si OSM no trae altura, tono más oscuro a más altura), luz lateral y cielo con niebla de horizonte; visibles al inclinar (botón 3D o modo "seguir camión", cámara de persecución a 66°).
- **Avisos**: tarjeta negra (blanca en oscuro) con ícono de color, `aria-live`, máximo 3, 4.8 s.
- **Estados**: esqueleto con brillo mientras carga la ruta, botón principal deshabilitado con "Calculando ruta…", estado vacío cuando nadie llega al 60 %.

## Movimiento

`cubic-bezier(.16, 1, .3, 1)`, 150–650 ms. Números que se animan a su nuevo valor, entrada de avisos desde abajo, latidos solo en lo que está en vivo. Todo respeta `prefers-reduced-motion`.

## Honestidad de datos

Cada número es en vivo, calculado o marcado como simulado/supuesto: "simulado en Wokwi", "Perfil de demostración", "Lectura de ejemplo · valores simulados", nota de supuestos de diésel y CO₂.

## Laboratorio de rutas

Explica el algoritmo con el mismo lenguaje del mapa: gris punteado = opciones que se evalúan (con etiqueta de km), tinta = ruta armada, rojo punteado = tramos que 2-opt quita, verde = tramo elegido y ruta final por calles. Panel con narración (`aria-live`), pasos 1–6 con check, tabla de distancias en escala de tinta, barras de comparación y ahorro. Reproducción con pausa, paso a paso y velocidad 1× / 2× / 4×. La ruta fija de comparación pasa por todos los contenedores en su mejor orden, para que el ahorro medido sea solo el de no visitar los vacíos.

