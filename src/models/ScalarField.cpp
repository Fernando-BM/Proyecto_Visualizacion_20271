#include "models/ScalarField.h"

void ScalarField::setResolution(int width, int height)
{
    m_width = width;
    m_height = height;
    initTexture();
}

void ScalarField::setGrid(Grid* newGrid)
{
    m_grid = newGrid;

    // Vuelve a subir el VBO/EBO y actualiza m_numIndices y m_model_mat
    initGeometry();
}

void ScalarField::initTexture()
{
    if (m_fieldTexture != 0)
    {
        glDeleteTextures(1, &m_fieldTexture);
    }

    glGenTextures(1, &m_fieldTexture);
    glBindTexture(GL_TEXTURE_2D, m_fieldTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, m_width, m_height, 0, GL_RED, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void ScalarField::init()
{
    // Genera identificadores de OpenGL
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // Crea la textura del campo escalar
    initTexture();
}

void ScalarField::initGeometry()
{
    if (!m_grid) return;

    const auto& vertices = m_grid->m_vertices;
    const auto& indices  = m_grid->m_indices;

    glBindVertexArray(VAO);

    // Sube el vector de vértices al VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertices.size(), &vertices[0], GL_DYNAMIC_DRAW);

    // Sube el vector de índices al EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indices.size(), &indices[0], GL_DYNAMIC_DRAW);

    // Localización 0: posición (x, y, z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Grid::Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    m_numIndices = static_cast<GLsizei>(indices.size());

    // Posiciona el plano en Y justo por encima del punto más alto de la malla
    float valMin = m_grid->m_minY;
    float valMax = m_grid->m_maxY;
    float margin = (valMax - valMin) * 0.15f; // 15% de la altura total como separación
    if (margin < 0.5f) margin = 0.5f;         // Separación mínima si la función es muy plana

    m_model_mat = glm::translate(m_grid->m_model_mat, glm::vec3(0.0f, valMax + margin, 0.0f));
}

void ScalarField::renderModel(const glm::mat4& view, const glm::mat4& projection, int primitive, bool /*printInfo*/)
{
    if (!m_grid) return;

    m_shaderProgram->use();

    // Matrices de transformación
    m_shaderProgram->setMat4x4("model", m_model_mat);
    m_shaderProgram->setMat4x4("view", view);
    m_shaderProgram->setMat4x4("projection", projection);

    // Uniforms para el mapa de colores y los contornos
    m_shaderProgram->setInt("functionType", m_grid->m_function);
    m_shaderProgram->setFloat("minValue", m_grid->m_minY);
    m_shaderProgram->setFloat("maxValue", m_grid->m_maxY);
    m_shaderProgram->setFloat("numIsolines", m_numIsolines);
    m_shaderProgram->setFloat("contourThickness", m_contourThickness);
    m_shaderProgram->setInt("showContours", m_showContours);

    // Dibuja la geometría del campo escalar
    glBindVertexArray(VAO);
    glDrawElements(primitive, m_numIndices, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void ScalarField::updateModel(float deltaTime, const glm::vec3& axis)
{
    // Sin tecla presionada no hay rotación
    if (axis == glm::vec3(0.0f)) return;

    // deltaTime se usa como ángulo en grados por frame
    glm::mat4 rotation = glm::rotate(glm::mat4(1.0f), glm::radians(deltaTime), axis);

    // Multiplica por la izquierda para rotar sobre los ejes globales
    m_model_mat = rotation * m_model_mat;
}

void ScalarField::finish()
{
    glDeleteTextures(1, &m_fieldTexture);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);        
}