#version 410 core

in float scalarValue;
out vec4 color;

uniform int   functionType;
uniform float minValue;
uniform float maxValue;
uniform float numIsolines;
uniform float contourThickness;
uniform bool  showContours;

// Interpola linealmente un gradiente de 3 colores
vec3 mix3(vec3 c0, vec3 c1, vec3 c2, float t)
{
    if (t < 0.5)
        return mix(c0, c1, t * 2.0);
    return mix(c1, c2, (t - 0.5) * 2.0);
}

// --- Mapas de color para cada funcion ---

// 0: Ondas radiales (Viridis simplificado)
vec3 mapViridis(float t)
{
    vec3 c0 = vec3(0.27, 0.00, 0.33);
    vec3 c1 = vec3(0.13, 0.57, 0.55);
    vec3 c2 = vec3(0.99, 0.91, 0.14);
    return mix3(c0, c1, c2, t);
}

// 1: Olas de mar (Azul abisal -> turquesa -> espuma blanca)
vec3 mapWaves(float t)
{
    vec3 c0 = vec3(0.02, 0.08, 0.28);
    vec3 c1 = vec3(0.05, 0.52, 0.65);
    vec3 c2 = vec3(0.92, 0.97, 1.00);
    return mix3(c0, c1, c2, t);
}

// 2: Himmelblau (Plasma: indigo -> magenta -> amarillo)
vec3 mapHimmelblau(float t)
{
    vec3 c0 = vec3(0.05, 0.03, 0.53);
    vec3 c1 = vec3(0.80, 0.28, 0.47);
    vec3 c2 = vec3(0.94, 0.97, 0.13);
    return mix3(c0, c1, c2, t);
}

// 3: Silla Gaussiana (Indigo -> turquesa -> marfil -> ambar -> carmesi)
vec3 mapSaddle(float t)
{
    vec3 c0 = vec3(0.15, 0.10, 0.45);
    vec3 c1 = vec3(0.15, 0.65, 0.70);
    vec3 c2 = vec3(0.96, 0.95, 0.88);
    vec3 c3 = vec3(0.95, 0.62, 0.15);
    vec3 c4 = vec3(0.70, 0.08, 0.18);

    if (t < 0.25) return mix(c0, c1, t / 0.25);
    if (t < 0.50) return mix(c1, c2, (t - 0.25) / 0.25);
    if (t < 0.75) return mix(c2, c3, (t - 0.50) / 0.25);
    return mix(c3, c4, (t - 0.75) / 0.25);
}

// 4: Onda Senoidal (Escala divergente con centro en gris pizarra)
vec3 mapSineWave(float t)
{
    vec3 c0 = vec3(0.10, 0.70, 0.95);
    vec3 c1 = vec3(0.22, 0.25, 0.30);
    vec3 c2 = vec3(1.00, 0.55, 0.15);
    return mix3(c0, c1, c2, t);
}

vec3 getColor(int type, float t)
{
    if (type == 0) return mapViridis(t);
    if (type == 1) return mapWaves(t);
    if (type == 2) return mapHimmelblau(t);
    if (type == 3) return mapSaddle(t);
    if (type == 4) return mapSineWave(t);
    return vec3(t);
}

void main()
{
    // Normalizar valor escalar
    float range = max(maxValue - minValue, 1e-5);
    float t = clamp((scalarValue - minValue) / range, 0.0, 1.0);

    vec3 fragColor = getColor(functionType, t);

    // Dibujar isolineas (contornos)
    if (showContours && numIsolines > 0.0)
    {
        float scaled = t * numIsolines;
        float edgeDist = abs(fract(scaled - 0.5) - 0.5) / max(fwidth(scaled), 1e-5);
        float lineFactor = 1.0 - smoothstep(0.0, 1.0 + contourThickness * 10.0, edgeDist);
        fragColor = mix(fragColor, vec3(0.06, 0.06, 0.08), lineFactor * 0.85);
    }

    color = vec4(fragColor, 1.0);
}