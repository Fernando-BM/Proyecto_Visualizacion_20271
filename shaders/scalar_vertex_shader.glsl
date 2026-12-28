#version 410 core
layout (location = 0) in vec3 position;

out float scalarValue;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    // Guardar la altura real para el mapa de colores y los contornos
    scalarValue = position.y;

    // Aplanar la geometría a Y = 0.0 para proyectarla como un plano 2D
    vec3 flatPos = vec3(position.x, 0.0, position.z);
    gl_Position = projection * view * model * vec4(flatPos, 1.0);
}