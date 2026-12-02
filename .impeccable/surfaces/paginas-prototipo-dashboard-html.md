---
version: 1
slug: "paginas-prototipo-dashboard-html"
primary_target: "paginas/prototipo-dashboard.html"
related_targets: []
---

# Surface brief: municipal + citizen dashboard

Scope: `paginas/prototipo-dashboard.html`. Mode: Operate (the visitor completes a task: watch live containers, dispatch the optimized collection run, see the citizen side). Primary screen: a laptop or projector in a live presentation to the professor and the InnovaTecNM jury. It reflows to any window size, with no device frame.

Task and content: live EcoSensor EL-001 (Wokwi via MQTT), 5 simulated containers, optimized route over real streets, savings in km, diesel and CO₂, a dispatch run with stops, and the citizen's points, deposits, nearest container and rewards (demo profile, labeled). Constraints are in PRODUCT.md.

## Direction contract

THESIS: The map is the product. A single floating panel tells the run as a trip: sensor → stops → savings. It refuses the admin-dashboard arrangement of a nav rail, a row of KPI cards, a legend box and a status bar.

OWN-WORLD: Mobility-app grammar, pinned by the user. Near-white vector map (Stadia Alidade Smooth). Ink-black controls and type on white sheets with 16px radius and one soft offset shadow. Green is the single accent: savings, live and done states. Status dots: green, amber, red. Inter throughout with tabular numerals. Material Symbols Rounded is the only icon set.

STORY: In 5 seconds the jury sees which container is full, the black route that visits only what needs it, and how much it saves. Pressing "Iniciar recorrido" sends a top-down truck along the streets. It stops with "Recolectando…" and each container drops to 0%. The citizen view shows the same Wokwi deposit landing as points.

FIRST VIEWPORT: Full-bleed map. A 400px panel floats on the left, inset 16px: brand, a Municipal/Ciudadano segmented control, the live sensor card, the trip summary (km and % saved, large), the stop timeline, and a sticky black primary button. A vertical control stack sits on the right: layers, 3D, recenter, follow truck. Below 900px the panel becomes a draggable bottom sheet.

FORM: Pinned by the user (ride-hailing trip screen); no roll. seed: none (unavailable)

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance
