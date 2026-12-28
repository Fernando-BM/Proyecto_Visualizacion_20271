#include "models/VectorField.h"

std::vector<VectorField::Sample> VectorField::sampleGradients(float planeHeight)
{
    const auto& verts = m_grid->m_vertices;
    int width = m_grid->m_width;
    int depth = m_grid->m_depth;

    // Calcula cada cuantos vertices dibujar un glifo segun el tamaño actual de la malla
    int stepX = std::max(1, width / m_step);
    int stepZ = std::max(1, depth / m_step);

    // Deja solo unos pocos vertices de margen 
    int startX = std::max(1, stepX / 4);
    int startZ = std::max(1, stepZ / 4);

    std::vector<Sample> samples;
    m_maxMag = 1e-5f;

    for (int z = startZ; z < depth - 1; z += stepZ)
    {
        for (int x = startX; x < width - 1; x += stepX)
        {
            int idx      = z * width + x;
            int idxRight = z * width + (x + 1);
            int idxLeft  = z * width + (x - 1);
            int idxDown  = (z + 1) * width + x;
            int idxUp    = (z - 1) * width + x;

            float dfdx = (verts[idxRight].position.y - verts[idxLeft].position.y) * 0.5f;
            float dfdz = (verts[idxDown].position.y  - verts[idxUp].position.y)   * 0.5f;

            float mag = std::sqrt(dfdx * dfdx + dfdz * dfdz);
            if (mag > m_maxMag) m_maxMag = mag;

            glm::vec3 origin(verts[idx].position.x, planeHeight, verts[idx].position.z);
            float h = verts[idx].position.y;
            samples.push_back({origin, glm::vec2(dfdx, dfdz), mag, h});
        }
    }

    return samples;
}

std::vector<VectorField::VectorVertex> VectorField::buildLines(const std::vector<Sample>& samples)
{
    std::vector<VectorVertex> triVerts;
    // Cada linea sera un rectangulo delgado (2 triangulos = 6 vertices)
    // para que mantenga grosor consistente en cualquier GPU
    triVerts.reserve(samples.size() * 6);

    int stepX = std::max(1, m_grid->m_width / m_step);
    int stepZ = std::max(1, m_grid->m_depth / m_step);

    // Mismo factor de escalamiento para todas las lineas sin cruzar celdas vecinas
    float length     = std::min(stepX, stepZ) * m_arrowScale;
    float halfLength = length * 0.5f;
    float halfWidth  = length * 0.04f;
    float minY  = m_grid->m_minY;
    float range = std::max(m_grid->m_maxY - minY, 1e-5f);

    for (const auto& s : samples)
    {
        if (s.mag < 1e-5f) continue;
        
        float tHeight = glm::clamp((s.height - minY) / range, 0.0f, 1.0f);

        glm::vec2 dir  = s.grad / s.mag;
        glm::vec2 perp(-dir.y, dir.x);

        glm::vec2 center(s.origin.x, s.origin.z);
        glm::vec2 pStart = center - dir * halfLength;
        glm::vec2 pEnd   = center + dir * halfLength;

        float y = s.origin.y;

        // 4 esquinas del segmento rectangular
        glm::vec3 iL(pStart.x - perp.x * halfWidth, y, pStart.y - perp.y * halfWidth);
        glm::vec3 iR(pStart.x + perp.x * halfWidth, y, pStart.y + perp.y * halfWidth);
        glm::vec3 fL(pEnd.x   - perp.x * halfWidth, y, pEnd.y   - perp.y * halfWidth);
        glm::vec3 fR(pEnd.x   + perp.x * halfWidth, y, pEnd.y   + perp.y * halfWidth);

        // 2 triangulos = 1 linea gruesa
        triVerts.push_back({iL, tHeight});
        triVerts.push_back({iR, tHeight});
        triVerts.push_back({fR, tHeight});

        triVerts.push_back({iL, tHeight});
        triVerts.push_back({fR, tHeight});
        triVerts.push_back({fL, tHeight});
    }

    return triVerts;
}

std::vector<VectorField::VectorVertex> VectorField::buildArrows(const std::vector<Sample>& samples)
{
    std::vector<VectorVertex> triVerts;
    // Cada flecha son 3 triangulos (2 para el cuerpo + 1 para la punta) = 9 vertices
    triVerts.reserve(samples.size() * 9);

    int stepX = std::max(1, m_grid->m_width / m_step);
    int stepZ = std::max(1, m_grid->m_depth / m_step);

    // Evita que las flechas crezcan demasiado cuando hay muy pocas por eje
    float baseLength = std::min(stepX, stepZ) * m_arrowScale;
    float capLength  = std::min(m_grid->m_width, m_grid->m_depth) * 0.08f; // Maximo del plano
    float maxLength  = std::min(baseLength, capLength);

    // Controla el grosor del tallo y la punta
    float bodyWidth = maxLength * 0.06f;
    float headWidth = maxLength * 0.18f;

    float minY  = m_grid->m_minY;
    float range = std::max(m_grid->m_maxY - minY, 1e-5f);

    for (const auto& s : samples)
    {
        if (s.mag < 1e-5f) continue;

        float tHeight = glm::clamp((s.height - minY) / range, 0.0f, 1.0f);

        glm::vec2 dir  = s.grad / s.mag;
        glm::vec2 perp(-dir.y, dir.x); // Vector perpendicular a la direccion

        // La longitud sigue reflejando la magnitud del gradiente
        float length     = (s.mag / m_maxMag) * maxLength;
        float headLength = length * 0.30f;

        glm::vec2 o(s.origin.x, s.origin.z);
        glm::vec2 headBase = o + dir * (length - headLength);
        glm::vec2 tipPos   = o + dir * length;

        float y = s.origin.y;

        // 4 esquinas del cuerpo rectangular
        glm::vec3 bL(o.x - perp.x * bodyWidth, y, o.y - perp.y * bodyWidth);
        glm::vec3 bR(o.x + perp.x * bodyWidth, y, o.y + perp.y * bodyWidth);
        glm::vec3 tL(headBase.x - perp.x * bodyWidth, y, headBase.y - perp.y * bodyWidth);
        glm::vec3 tR(headBase.x + perp.x * bodyWidth, y, headBase.y + perp.y * bodyWidth);

        // Cuerpo de la flecha (2 triangulos = 6 vertices)
        triVerts.push_back({bL, tHeight});
        triVerts.push_back({bR, tHeight});
        triVerts.push_back({tR, tHeight});

        triVerts.push_back({bL, tHeight});
        triVerts.push_back({tR, tHeight});
        triVerts.push_back({tL, tHeight});

        // 3 vertices de la punta triangular
        glm::vec3 pL(headBase.x - perp.x * headWidth, y, headBase.y - perp.y * headWidth);
        glm::vec3 pR(headBase.x + perp.x * headWidth, y, headBase.y + perp.y * headWidth);
        glm::vec3 tip(tipPos.x, y, tipPos.y);

        // Punta de la flecha (1 triangulo = 3 vertices)
        triVerts.push_back({pL,  tHeight});
        triVerts.push_back({pR,  tHeight});
        triVerts.push_back({tip, tHeight});
    }

    return triVerts;
}

void VectorField::init()
{
    // Genera identificadores de OpenGL
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
}

void VectorField::initGeometry()
{
    if (!m_grid) return;

    const auto& verts = m_grid->m_vertices;
    if (m_grid->m_width < 3 || m_grid->m_depth < 3 || verts.empty()) return;

    // Calcula la altura del plano (justo arriba del campo escalar)
    float minY        = m_grid->m_minY;
    float maxY        = m_grid->m_maxY;
    float margin      = std::max((maxY - minY) * 0.15f, 0.5f);
    float planeHeight = maxY + margin + 0.05f;

    // 1. Calcular gradientes en los puntos muestreados
    std::vector<Sample> samples = sampleGradients(planeHeight);

    // 2. Generar la geometria segun el modo seleccionado
    std::vector<VectorVertex> vectors;
    if (m_mode == 0) vectors = buildLines(samples);
    else if (m_mode == 1) vectors = buildArrows(samples);

    // 3. Subir vertices a la GPU
    m_numVertices = static_cast<int>(vectors.size());
    if (m_numVertices == 0) return;

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vectors.size() * sizeof(VectorVertex), vectors.data(), GL_DYNAMIC_DRAW);

    // location 0: posicion (x, y, z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VectorVertex), (void*)0);
    glEnableVertexAttribArray(0);

    // location 1: magnitud del vector
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(VectorVertex), (void*)offsetof(VectorVertex, magnitude));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Hereda la misma transformacion que Grid
    m_model_mat = m_grid->m_model_mat;
}

void VectorField::renderModel(const glm::mat4& view, const glm::mat4& projection, int /*primitive*/, bool /*printInfo*/)
{
    if (m_numVertices == 0) return;

    m_shaderProgram->use();
    m_shaderProgram->setMat4x4("model", m_model_mat);
    m_shaderProgram->setMat4x4("view", view);
    m_shaderProgram->setMat4x4("projection", projection);
    m_shaderProgram->setFloat("maxMag", 1.0f);
    m_shaderProgram->setInt("useUniformColor", m_useUniformColor ? 1 : 0);
    m_shaderProgram->setInt("colorMap", m_colorMap);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, m_numVertices);
    glBindVertexArray(0);
}

void VectorField::updateModel(float deltaTime, const glm::vec3& axis)
{
    // Sin tecla presionada no hay rotacion
    if (axis == glm::vec3(0.0f)) return;

    // deltaTime se usa como ángulo en grados por frame
    glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), glm::radians(deltaTime), axis);

    // Multiplica por la izquierda para rotar sobre los ejes globales
    m_model_mat = rotation * m_model_mat;
}

void VectorField::finish()
{
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void VectorField::setGrid(Grid* newGrid)
{
    m_grid = newGrid;
    initGeometry();
}

void VectorField::setStep(int step)
{
    m_step = std::max(5, step);
    initGeometry();
}

void VectorField::setArrowScale(float scale)
{
    m_arrowScale = scale;
    initGeometry();
}

void VectorField::setMode(int mode)
{
    m_mode = mode;
    initGeometry();
}