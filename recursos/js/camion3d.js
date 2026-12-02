/*
 * Camión recolector en 3D para MapLibre GL.
 * Se arma con piezas extruidas (fill-extrusion) que se recalculan según
 * posición, rumbo y zoom. La escala es pareja en largo, ancho y alto para
 * que el camión conserve su forma en cualquier zoom o inclinación.
 *
 *   const camion = crearCamion3D(map, { id: 'camion' });
 *   map.on('style.load', () => camion.agregarCapas());
 *   camion.set([lng, lat], rumboEnGrados);
 */
(function () {
    // Medidas en metros de un camión compactador real (≈ 10 m × 2.5 m × 3.6 m).
    // x: izquierda (−) / derecha (+) · y: atrás (−) / adelante (+) · b: base · h: altura
    const VERDE = '#12b76a', VERDE_OSC = '#0a7f49', TINTA = '#0b0b0c', CABINA = '#1b1d21', VIDRIO = '#a9bccf';
    const PIEZAS = [
        // llantas (traseras dobles)
        { x: [-1.35, -0.95], y: [-3.9, -3.0], b: 0, h: .95, c: TINTA },
        { x: [0.95, 1.35], y: [-3.9, -3.0], b: 0, h: .95, c: TINTA },
        { x: [-1.35, -0.95], y: [-2.8, -1.9], b: 0, h: .95, c: TINTA },
        { x: [0.95, 1.35], y: [-2.8, -1.9], b: 0, h: .95, c: TINTA },
        { x: [-1.35, -0.95], y: [2.6, 3.5], b: 0, h: .95, c: TINTA },
        { x: [0.95, 1.35], y: [2.6, 3.5], b: 0, h: .95, c: TINTA },
        // chasis
        { x: [-1.05, 1.05], y: [-4.6, 4.6], b: .35, h: .8, c: '#2a2d33' },
        // caja compactadora
        { x: [-1.25, 1.25], y: [-4.5, 1.4], b: .8, h: 3.45, c: VERDE },
        { x: [-1.27, 1.27], y: [-3.55, -3.35], b: .85, h: 3.66, c: VERDE_OSC },
        { x: [-1.27, 1.27], y: [-2.0, -1.8], b: .85, h: 3.66, c: VERDE_OSC },
        { x: [-1.27, 1.27], y: [-.45, -.25], b: .85, h: 3.66, c: VERDE_OSC },
        { x: [-1.15, 1.15], y: [-5.0, -4.5], b: .7, h: 3.1, c: VERDE_OSC },   // tolva trasera
        { x: [-1.1, 1.1], y: [-4.3, 1.2], b: 3.45, h: 3.55, c: '#0f9a5a' },    // techo
        // cabina
        { x: [-1.2, 1.2], y: [1.7, 4.4], b: .8, h: 2.95, c: CABINA },
        { x: [-1.22, 1.22], y: [3.0, 4.1], b: 1.85, h: 2.7, c: VIDRIO },      // ventanas laterales
        { x: [-1.05, 1.05], y: [4.4, 4.55], b: 1.75, h: 2.75, c: VIDRIO },     // parabrisas
        { x: [-.6, .6], y: [2.4, 2.75], b: 2.95, h: 3.15, c: '#f2a51a' },     // torreta
        { x: [-1.2, 1.2], y: [4.55, 4.8], b: .35, h: 1.0, c: TINTA },         // defensa
        { x: [-1.5, -1.2], y: [3.9, 4.05], b: 1.7, h: 2.3, c: TINTA },        // espejos
        { x: [1.2, 1.5], y: [3.9, 4.05], b: 1.7, h: 2.3, c: TINTA },
    ];
    const SOMBRA = { x: [-1.7, 1.7], y: [-5.3, 5.2] };

    window.crearCamion3D = function (map, opciones = {}) {
        const id = opciones.id || 'camion';
        // Tamaño en pantalla: ≈ 6× el real al acercarse; crece al alejarse para no perderse.
        const escalaDe = opciones.escala || (z => Math.min(22, Math.max(6, 6 * 2 ** (17.2 - z))));
        let pos = opciones.pos || [0, 0], rumbo = 0, visible = true;

        function geo() {
            if (!visible) return { type: 'FeatureCollection', features: [] };
            const k = escalaDe(map.getZoom()), t = rumbo * Math.PI / 180, lat = pos[1] * Math.PI / 180;
            const ad = [Math.sin(t), Math.cos(t)], de = [Math.cos(t), -Math.sin(t)];   // adelante / derecha en (este, norte)
            const aGeo = (x, y) => {
                const e = (x * de[0] + y * ad[0]) * k, n = (x * de[1] + y * ad[1]) * k;
                return [pos[0] + e / (111320 * Math.cos(lat)), pos[1] + n / 110540];
            };
            const caja = q => [[aGeo(q.x[0], q.y[0]), aGeo(q.x[1], q.y[0]), aGeo(q.x[1], q.y[1]), aGeo(q.x[0], q.y[1]), aGeo(q.x[0], q.y[0])]];
            return {
                type: 'FeatureCollection',
                features: [
                    { type: 'Feature', properties: { sombra: true }, geometry: { type: 'Polygon', coordinates: caja(SOMBRA) } },
                    ...PIEZAS.map(q => ({ type: 'Feature', properties: { c: q.c, b: q.b * k, h: q.h * k }, geometry: { type: 'Polygon', coordinates: caja(q) } }))
                ]
            };
        }
        function pintar() { const s = map.getSource(id); if (s) s.setData(geo()); }
        map.on('zoom', pintar);

        return {
            agregarCapas() {
                if (map.getSource(id)) return;
                map.addSource(id, { type: 'geojson', data: geo() });
                map.addLayer({ id: id + '-sombra', type: 'fill', source: id, filter: ['has', 'sombra'], paint: { 'fill-color': '#000', 'fill-opacity': .18 } });
                map.addLayer({
                    id: id + '-3d', type: 'fill-extrusion', source: id, filter: ['!', ['has', 'sombra']],
                    paint: { 'fill-extrusion-color': ['get', 'c'], 'fill-extrusion-base': ['get', 'b'], 'fill-extrusion-height': ['get', 'h'], 'fill-extrusion-opacity': 1, 'fill-extrusion-vertical-gradient': false }
                });
            },
            set(p, r) { pos = p; if (r !== undefined) rumbo = r; pintar(); return this; },
            getLngLat() { return { lng: pos[0], lat: pos[1] }; },
            mostrar(v) { visible = v; pintar(); },
        };
    };
})();
