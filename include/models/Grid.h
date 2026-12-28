#ifndef GRID_H
#define GRID_H

#include <vector>
#include <glm/glm.hpp>

#include "Model.h"

/**
 * @class Grid
 * @brief Clase para modelar una malla de superficie, aplicando una funcion 
 */
class Grid : public Model
{
public:
    /**
     * @struct Vertex
     * @brief Estructura de datos que contiene la posicion de un vertice
     */
    struct Vertex 
    {
        // Posicion del vertice
        glm::vec3 position;

        /**
         * @brief Asigna los valores (x,y,z) para lo posicion del vertice
         */
        void InitVertex(float x, float y, float z);        
    };
    
    // Numero de vertices a lo largo del eje X
    int m_width;
    // Numero de vertices a lo largo del eje Z
    int m_depth;
    // Funcion seleccionada
    int m_function;
    // Valor minimo de Y
    float m_minY;
    // Valor maximo de Y
    float m_maxY;
    // Vertices de la malla
    std::vector<Vertex> m_vertices;
    // Indices de la malla
    std::vector<uint> m_indices;
    // Material del modelo
    glm::mat4 m_model_mat;

    Grid(ShaderProgram* program, int width = 100, int depth = 100, float scale = 3.0f, float domain = 5.0f, int functionType = 0)
        : Model(program), m_width{width}, m_depth{depth}, m_function{functionType}, m_scale{scale}, m_domain{domain}
    {
        init();
        initGeometry();        
    }

    void initGeometry() override;
    void init() override;
    void renderModel(const glm::mat4& view, const glm::mat4& projection, int primitive, bool printInfo) override;
    void updateModel(float deltaTime, const glm::vec3& axis) override;
    void finish() override;

    /**
     * @brief Modifica el dominio, el largo y ancho de la malla
     * 
     * @param width Ancho de la malla
     * @param depth Largo de la malla
     * @param scale Escala en Y
     * @param domain Dominio de la malla
     */
    void reconfigure(int width, int depth, float scale, float domain);

private:            
    // Escalamiento de resultados de la funcion
    float m_scale;
    // Limites del dominio
    float m_domain;    
    // Minimo evaluado en X
    float m_minX;
    // Maximo evaluado en X
    float m_maxX;
    // Minimo evaluado en Z
    float m_minZ;
    // Maximo evaluado en Z
    float m_maxZ;
    // Nombre de la funcion
    std::string functionName;

    /**
     * @brief Evalua con la funcion un rango de valores (x,z) para obtener
     *        una altura y generar vertices 
     * 
     * @param vertices Almacena posiciones de los vertices generados
     */
    void InitVertices(std::vector<Vertex>& vertices);

    /**
     * @brief Genera indices para pintarlo con triangulos
     * 
     * @param indices Almacena indices de los triangulos esperados
     */
    void InitIndexes(std::vector<uint>& indices);  
    
    /**
     * @brief Imprime la informacion del modelo (numero de vertices, puntos maximos (x,y,z) y puntos minimos (x,y,z))
     */
    void printModelInfo();

    /**
     * @brief Evalua un punto (x, z) con la funcion que haya sido seleccionada
     * 
     * @param x Valor del eje X
     * @param z Valor del eje Z
     * @param time Tiempo
     * @return Valor obtenido al evaluar (x, z)
     */
    float evaluateFunc(float x, float z, float time);    
};

#endif