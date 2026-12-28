#include "models/Grid.h"

void Grid::printModelInfo()
{
    std::cout << "========================================" << std::endl;
    std::cout << "        INFORMACIÓN DEL MODELO          " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "  Nombre de la funcion : " << functionName << std::endl;
    std::cout << "  Cantidad de vértices : " << m_width << " x " << m_depth << std::endl;
    std::cout << "  Dominio: [" << -m_domain << ", " << m_domain << "] " << std::endl;
    std::cout << "  Escala en Y: " << m_scale << std::endl;
    std::cout << "  Valor mínimo : " << m_minY << " en (" << m_minX << ", " << m_minZ << ")" << std::endl;
    std::cout << "  Valor máximo : " << m_maxY << " en (" << m_maxX << ", " << m_maxZ << ")" << std::endl;
    std::cout << "========================================" << std::endl << std::endl;
}


float Grid::evaluateFunc(float x, float z, float time)
{
    switch (m_function)
    {
        // 0: "Ondas radiales" (interferencia de dos ondas radiales opuestas)
        case 0: {
            float c1x = 0.5f * std::cos(time);
            float c1z = 0.5f * std::sin(time);
            float c2x = -c1x;
            float c2z = -c1z;

            float r1 = std::hypot(x - c1x, z - c1z);
            float r2 = std::hypot(x - c2x, z - c2z);

            float onda1 = std::sin(20.0f * r1 - 4.0f * time);
            float onda2 = std::sin(20.0f * r2 + 4.0f * time);

            return 0.5f * (onda1 - onda2);
        }

        // 1: "Olas de mar"
        case 1: {
            float o1 = std::sin(x * 6.0f + z * 2.0f - time * 1.8f);
            float o2 = std::sin(x * -4.0f + z * 7.0f - time * 1.3f);
            float o3 = std::sin(x * 9.0f - z * 5.0f - time * 2.2f);
            float o4 = std::sin(x * -2.0f - z * 8.0f - time * 1.5f);

            float sea = 0.35f * o1 + 0.30f * o2 + 0.20f * o3 + 0.15f * o4;
            return sea;
        }

        // 2: "Himmelblau"
        case 2: {
            float hx = x * 3.5f;
            float hz = z * 3.5f;
            float a = hx * hx + hz - 11.0f;
            float b = hx + hz * hz - 7.0f;
            float h = a * a + b * b;

            float norm = std::log(1.0f + h) / std::log(1.0f + 800.0f);
            return norm * 2.0f - 1.0f;
        }

        // 3: "Silla Gaussiana"
        case 3: {
            float sx = x * 2.0f;
            float sz = z * 2.0f;
            float r2 = sx * sx + sz * sz;
            float gauss = (sx * sx - sz * sz) * std::exp(-r2);

            return gauss;
        }

        // 4: "Onda Senoidal"
        case 4: {
            float len = std::hypot(1.0f, 0.4f);
            float dx = 1.0f / len;
            float dz = 0.4f / len;

            return std::sin((x * dx + z * dz) * 6.0f - time * 1.5f);
        }

        default:
            return 0.0f;
    }
}

void Grid::reconfigure(int width, int depth, float scale, float domain)
{
    m_width = width;
    m_depth = depth;
    m_scale = scale;
    m_domain = domain;

    // Reinicia min/max antes de volver a evaluar la función
    m_minY =  std::numeric_limits<float>::max();
    m_maxY = -std::numeric_limits<float>::max();

    // Reconstruye vértices, índices, VBO, EBO y m_model_mat
    initGeometry();
}

void Grid::Vertex::InitVertex(float x, float y, float z)
{
    position = glm::vec3(x, y, z);
}

void Grid::InitVertices(std::vector<Vertex>& vertices)
{
    int ind = 0;
    double worldX, worldZ = 0.0;
    int halfDepth = m_depth/2;
    int halfWidth = m_width/2;

    float scalingFactor = ((float) halfDepth)/((float) m_domain);

    // Reinicia min/max antes de volver a evaluar la función
    m_minY =  std::numeric_limits<float>::max();
    m_maxY = -std::numeric_limits<float>::max();

    for(int z = -halfDepth; z < halfDepth; z++){
        for(int x = -halfWidth; x < halfWidth; x++){
            worldX = (double)x/scalingFactor;
            worldZ = (double)z/scalingFactor;

            float y = evaluateFunc(worldX, worldZ, 0.0);

            // Obtiene valores minimo y maximo Y
            if (y < m_minY) m_minY = y, m_minX = worldX, m_minZ = worldZ;
            if (y > m_maxY) m_maxY = y, m_maxX = worldX, m_maxZ = worldZ;

            vertices[ind].InitVertex(x,y,z);
            ind++;
        }
    }
}

void Grid::InitIndexes(std::vector<uint>& indexes)
{
    int ind = 0;

    for(int z = 0; z < m_depth-1; z++){
        for(int x = 0; x < m_width-1; x++){
            uint indBottomLeft = z * m_width + x;
            uint indTopLeft = (z+1) * m_width + x;
            uint indTopRight = (z+1) * m_width + (x+1);
            uint indBottomRight = z * m_width + (x+1);

            // Triangulo superior izquierdo
            indexes[ind++] = indBottomLeft;
            indexes[ind++] = indTopLeft;
            indexes[ind++] = indTopRight;

            // Triangulo inferior derecho
            indexes[ind++] = indBottomLeft;
            indexes[ind++] = indTopRight;
            indexes[ind++] = indBottomRight;
        }
    }
}

void Grid::init()
{
    // Genera identificadores
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
}

void Grid::initGeometry()
{
    int totalQuads = (m_width-1)*(m_depth-1);

    std::vector<Grid::Vertex> vertices;
    vertices.resize(m_width * m_depth);
    InitVertices(vertices);
    m_vertices = vertices;

    std::vector<unsigned int> indexes;    
    // Cada quad tiene 6 vertices
    indexes.resize(totalQuads*6);
    InitIndexes(indexes);
    m_indices = indexes;

    // Vincula VAO
    glBindVertexArray(VAO);

    // Carga los vertices en el VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertices.size(), &vertices[0], GL_STATIC_DRAW);

    // Carga los indices en el EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indexes[0]) * indexes.size(), &indexes[0], GL_STATIC_DRAW);

    // Localizacion 0: posicion del vertice (x,y,z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    // Desvincula VAO
    glBindVertexArray(0);

    // Escala dinamica para que la malla ocupe de -1.0 a 1.0 (dentro de los ejes de 1.5)
    float radious = 1.0f;
    float scaleX = radious / (m_width * 0.5f);
    float scaleZ = radious / (m_depth * 0.5f);

    m_model_mat = glm::mat4(1.0f);
    m_model_mat = glm::translate(m_model_mat, glm::vec3(0.0f));
    m_model_mat = glm::scale(m_model_mat, glm::vec3(scaleX, m_scale, scaleZ));
}

void Grid::renderModel(const glm::mat4& view, const glm::mat4& projection, int primitive, bool printInfo)
{
    // Imprime la informacion del archivo obj
    if (printInfo) 
    {
        if (m_function == 0) functionName = "Ondas radiales";
        else if (m_function == 1) functionName = "Olas de mar";
        else if (m_function == 2) functionName = "Himmelblau";
        else if (m_function == 3) functionName = "Silla Gaussiana";
        else if (m_function == 4) functionName = "Onda Senoidal";
        printModelInfo();
    }

    // Activa programa del shader
    m_shaderProgram->use();

    // Carga matriz de modelo
    m_shaderProgram->setMat4x4("model", m_model_mat);
    // Carga matriz de vista
    m_shaderProgram->setMat4x4("view", view);
    // Carga matriz de proyeccion
    m_shaderProgram->setMat4x4("projection", projection);
    // Carga el valor minimo y
    m_shaderProgram->setFloat("minY", m_minY);
    // Carga el valor maximo y
    m_shaderProgram->setFloat("maxY", m_maxY);

    glBindVertexArray(VAO);

    if (primitive == GL_POINTS) {
        glDrawArrays(GL_POINTS, 0, m_width * m_depth);
    } 
    else {
        glDrawElements(primitive, (m_width-1)*(m_depth-1)*6, GL_UNSIGNED_INT, 0);
    }

    glBindVertexArray(0);
}

void Grid::updateModel(float deltaTime, const glm::vec3& axis){
    // Sin tecla presionada no hay rotacion
    if (axis == glm::vec3(0.0f)) return;

    // deltaTime se usa como angulo en grados por frame
    glm::mat4 rotacion = glm::rotate(glm::mat4(1.0f), glm::radians(deltaTime), axis);

    // Multiplica por la izquierda para rotar sobre los ejes, girando sobre si mismo
    m_model_mat = rotacion * m_model_mat;
}

void Grid::finish(){
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}