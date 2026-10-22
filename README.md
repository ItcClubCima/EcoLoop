# EcoLoop

Proyecto desarrollado para InnovaTecNM 2026. EcoLoop es un sistema de gestion inteligente de reciclaje para municipios: contenedores con sensores IoT, optimizacion de rutas de recoleccion y una aplicacion ciudadana con sistema de puntos por reciclar.

Este repositorio funciona como repositorio de evidencias del proyecto: reune el prototipo funcional, el sketch tecnico 3D, el pitch interactivo y el material grafico de soporte.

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
| recursos/imagenes/arquitectura-hardware.png | Diagrama de la arquitectura de hardware del contenedor inteligente. |
| recursos/imagenes/infografia-general.png | Infografia general que resume el proyecto. |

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

## Autores

Equipo EcoLoop, ITC Club CIMA.

## Estado

Prototipo funcional, InnovaTecNM 2026.
