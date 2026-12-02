# Product

<!-- impeccable:product-schema 1 -->

## Platform

web

## Users

- **Primary evaluators:** the professor of Desarrollo Sustentable and the InnovaTecNM 2026 jury. They see EcoLoop in a live presentation, mostly on a laptop or projector, and must understand the system within seconds.
- **Personas the product is presented for:**
  - Municipal waste-collection operators in Cuautla, Morelos, who monitor container fill levels and dispatch collection routes.
  - Citizens who recycle, earn points per validated deposit, and redeem them at local businesses.

## Product Purpose

EcoLoop is a smart recycling management system for municipalities. IoT containers (the EcoSensor) measure fill level and lid openings. A municipal dashboard shows live container status and computes optimized collection routes that only visit containers that need it. A citizen experience rewards validated deposits with points. Success means less fuel, fewer kilometers and less CO₂ per collection run, and more separated, recovered waste.

## Positioning

The live chain is real, end to end: a simulated ESP32 EcoSensor (Wokwi) publishes MQTT data. The dashboard receives it, recomputes the route over real streets (OSRM / OpenStreetMap), and validates deposits with an anti-fraud rule: points only count if the lid opened **and** the fill level rose.

## Operating Context

- The demo runs Wokwi side by side with the dashboard, published on GitHub Pages (`itcclubcima.github.io/EcoLoop`).
- Repository of evidence: `index.html` (hub), `paginas/prototipo-dashboard.html` (municipal + citizen views), `paginas/pitch-interactivo.html`, `paginas/prototipo-3d.html` (technical sketch by phases), `wokwi/ecosensor/` (firmware, circuit), `recursos/imagenes/`.
- Language: Spanish (Mexico).

## Capabilities and Constraints

- Static HTML/CSS/JS, no build step, served by GitHub Pages; works opened locally (with a map fallback).
- Map: MapLibre GL; Stadia Maps styles (domain-authenticated, no key in code); automatic OpenFreeMap fallback; Esri satellite.
- Live data: MQTT over WebSocket (`broker.hivemq.com`), topic `ecoloop-itc/cuautla/contenedores/<id>/estado|depositos`. Container EL-001 (id 6, Av. Emiliano Zapata #789) is live; the other five are simulated and must be labeled as such.
- Routing: only containers ≥ 60%. Exact search for ≤ 8 stops, nearest neighbor + 2-opt beyond. Road distances from OSRM; fallback straight line × 1.3.
- Thresholds: < 40% OK, 40–79% review soon, ≥ 80% collect now (shared with firmware).
- Assumptions to disclose: 0.4 L diesel/km, 2.68 kg CO₂/L, depot location is assumed.

## Brand Commitments

- Name: EcoLoop. Team: Equipo EcoLoop, ITC Club CIMA. Event: InnovaTecNM 2026.
- The user asked for a mobility-app feel (like ride-hailing apps): black/white with **green as the single accent**. It must be inspired, not copied: no third-party logos, names or proprietary fonts.
- No fake device frames: the web page fills the browser window and reflows to any size.

## Evidence on Hand

- Sources (pitch "Fuentes" slide and README): SEMARNAT DBGIR 2020, PLoS ONE 2024 (Lahore), ISPRS 2025 (Dubai), Kuzhin et al. 2024, LGPGIR / LGCC / ODS 11-12-13.
- Hardware unit cost $1,400 MXN, with an itemized breakdown in the 3D sketch.
- Citizen profile, history and redemptions in the dashboard are demo data. Do not present them as real users.
- No testimonials, customers or pilot results exist. Do not fabricate any.

## Product Principles

1. Honest data: every number is either live, calculated, or labeled as simulated or assumed.
2. Understood in seconds: the jury should grasp "sensor → route → savings" at a glance.
3. Everything visible works: no dead buttons or decorative controls.
4. Sustainability is the point: savings in km, fuel and CO₂ are the hero metrics.

## Accessibility & Inclusion

Readable on a projector: large type and strong contrast. Keyboard operable. Respect reduced motion.
