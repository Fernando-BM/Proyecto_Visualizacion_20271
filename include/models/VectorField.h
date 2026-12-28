#ifndef VECTOR_FIELD_H
#define VECTOR_FIELD_H

#include "Model.h"
#include "models/Grid.h"

/**
 * @class VectorField
 * @brief Clase para modelar un campo vectorial de una funcion sobre una malla
 */
class VectorField : public Model
{
public:
    /**
     * @brief Construye un VectorField ligado a un Grid
     *
     * @param program Shader para renderizar el campo vectorial
     * @param grid    Apuntador a la malla de la funcion
     * @param step    Cantidad aproximada de glifos por eje
     */
    VectorField(ShaderProgram* program, Grid* grid, int step = 20)
        : Model(program), m_grid{grid}, m_step{step}
    {
        init();
        initGeometry();
    }

    void init() override;
    void initGeometry() override;
    void renderModel(const glm::mat4& view, const glm::mat4& projection, int primitive, bool printInfo) override;
    void updateModel(float deltaTime, const glm::vec3& axis) override;
    void finish() override;

    /**
     * @brief Actualiza la referencia de la malla y reconstruye los glifos
     *
     * @param newGrid Apuntador a la nueva malla
     */
    void setGrid(Grid* newGrid);

    void setStep(int step);
    void setArrowScale(float scale);
    void setMode(int mode);
    void setColorMap(int map)      { m_colorMap = map; }
    void setUniformColor(bool use) { m_useUniformColor = use; }

    int   getArrowsPerAxis() const { return m_step; }
    float getScaleFactor() const   { return m_arrowScale; }
    int   getMode() const          { return m_mode; }
    int   getColorMap() const      { return m_colorMap; }
    float getMaxMag() const        { return m_maxMag; }

private:
    struct VectorVertex
    {
        glm::vec3 pos;
        float magnitude; // Para colorear cada glifo según su magnitud
    };

    struct Sample
    {
        glm::vec3 origin;
        glm::vec2 grad;
        float mag;
        float height;
    };

    // Referencia a la malla donde se evalua f(x, z)
    Grid* m_grid = nullptr;

    // Parametros de los glifos
    int   m_step            = 20;    // Cantidad aproximada de glifos por eje
    float m_arrowScale      = 0.75f; // Longitud visual de los glifos
    float m_maxMag          = 1.0f;  // Magnitud maxima para normalizar el color
    int   m_numVertices     = 0;
    bool  m_useUniformColor = false;
    int   m_mode            = 0;     // 0 = Lineas, 1 = Flechas
    int   m_colorMap        = 0;     // 0 = Viridis, 1 = Plasma, 2 = Turbo

    /**
     * @brief Calcula el gradiente en los puntos muestreados de la malla
     */
    std::vector<Sample> sampleGradients(float planeHeight);

    /**
     * @brief Construye la geometria de los glifos tipo flecha (cuerpo + punta)
     */
    std::vector<VectorVertex> buildArrows(const std::vector<Sample>& samples);

    /**
     * @brief Construye la geometria de los glifos tipo linea
     */
    std::vector<VectorVertex> buildLines(const std::vector<Sample>& samples);
};

#endif