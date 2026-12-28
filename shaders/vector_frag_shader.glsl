#version 410 core

in float magnitude;
out vec4 color;

uniform float maxMag;
uniform int   useUniformColor;
uniform int   colorMap; 

// Interpola linealmente un gradiente de 3 colores
vec3 mix3(vec3 c0, vec3 c1, vec3 c2, float t)
{
    t = clamp(t, 0.0, 1.0);
    if (t < 0.5) return mix(c0, c1, t * 2.0);
    return mix(c1, c2, (t - 0.5) * 2.0);
}

// Interpola linealmente un gradiente de 4 colores
vec3 mix4(vec3 c0, vec3 c1, vec3 c2, vec3 c3, float t)
{
    t = clamp(t, 0.0, 1.0);
    if (t < 0.33) return mix(c0, c1, t / 0.33);
    if (t < 0.66) return mix(c1, c2, (t - 0.33) / 0.33);
    return mix(c2, c3, (t - 0.66) / 0.34);
}

// --- Mapas de color para el campo vectorial ---

vec3 colormapViridis(float t)
{
    vec3 c0 = vec3(0.267, 0.005, 0.329); // Morado
    vec3 c1 = vec3(0.190, 0.407, 0.556); // Azul verdoso
    vec3 c2 = vec3(0.208, 0.718, 0.472); // Verde
    vec3 c3 = vec3(0.993, 0.906, 0.144); // Amarillo
    return mix4(c0, c1, c2, c3, t);
}

vec3 colormapPlasma(float t)
{
    vec3 c0 = vec3(0.050, 0.030, 0.528); // Índigo
    vec3 c1 = vec3(0.610, 0.090, 0.620); // Magenta
    vec3 c2 = vec3(0.930, 0.475, 0.326); // Naranja
    vec3 c3 = vec3(0.940, 0.975, 0.131); // Amarillo
    return mix4(c0, c1, c2, c3, t);
}

vec3 colormapRainbow(float t)
{
    t = clamp(t, 0.0, 1.0);
    vec3 c0 = vec3(0.189, 0.072, 0.232); // Azul muy oscuro
    vec3 c1 = vec3(0.114, 0.624, 0.847); // Cian
    vec3 c2 = vec3(0.369, 0.847, 0.353); // Verde
    vec3 c3 = vec3(0.961, 0.788, 0.125); // Amarillo
    vec3 c4 = vec3(0.847, 0.153, 0.114); // Rojo

    if (t < 0.25) return mix(c0, c1, t / 0.25);
    if (t < 0.50) return mix(c1, c2, (t - 0.25) / 0.25);
    if (t < 0.75) return mix(c2, c3, (t - 0.50) / 0.25);
    return mix(c3, c4, (t - 0.75) / 0.25);
}

vec3 colormapCoolWarm(float t)
{
    vec3 c0 = vec3(0.230, 0.299, 0.754); // Azul frío
    vec3 c1 = vec3(0.865, 0.865, 0.865); // Neutro (gris claro)
    vec3 c2 = vec3(0.706, 0.016, 0.150); // Rojo cálido
    return mix3(c0, c1, c2, t);
}

vec3 colormapGrayscale(float t)
{
    t = clamp(t, 0.0, 1.0);
    return vec3(t, t, t);
}

vec3 getColor(int mapType, float t)
{
    if (mapType == 0) return colormapViridis(t);
    if (mapType == 1) return colormapPlasma(t);
    if (mapType == 2) return colormapRainbow(t);
    if (mapType == 3) return colormapCoolWarm(t);
    return colormapGrayscale(t);
}

void main()
{
    // Normalizar la magnitud respecto al máximo
    float t = clamp(magnitude / max(maxMag, 1e-5), 0.0, 1.0);

    vec3 fragColor = getColor(colorMap, t);

    color = vec4(fragColor, 1.0);
}