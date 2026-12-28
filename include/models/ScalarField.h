#ifndef SCALAR_FIELD_H
#define SCALAR_FIELD_H

#include "Model.h"
#include "models/Grid.h"

/**
 * @class ScalarField
 * @brief Clase para modelar un campo escalar de una funcion 
 */
class ScalarField : public Model
{
public:
    /**
     * @brief Construye un ScalarField ligado a un Grid
     *
     * @param program Shader para renderizar el campo escalar
     * @param grid    Apuntador a la malla de la funcion
     * @param width   Resolucion de la textura en el eje X
     * @param height  Resolucion de la textura en el eje Z
     */
    ScalarField(ShaderProgram* program, Grid* grid, int width = 512, int height = 512)
        : Model(program), m_grid{grid}, m_width{width}, m_height{height}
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
     * @brief Actualiza la referencia de la malla y lo reconstruye
     *
     * @param newGrid Apuntador a la nueva malla
     */
    void setGrid(Grid* newGrid);

    /**
     * @brief Actualiza el tamanio de la textura del campo escalar
     *
     * @param width  Nueva textura a lo ancho
     * @param height Nueva textura a lo largo
     */
    void setResolution(int width, int height);

    void setNumIsolines(float count)      { m_numIsolines = count; }
    void setShowContours(bool show)       { m_showContours = show ? 1 : 0; }
    void setContourThickness(float thick) { m_contourThickness = thick; }

    float  getNumIsolines() const       { return m_numIsolines; }
    bool   getShowContours() const      { return m_showContours != 0; }
    float  getContourThickness() const  { return m_contourThickness; }
    GLuint getTexture() const           { return m_fieldTexture; }
    int    getWidth() const             { return m_width; }
    int    getHeight() const            { return m_height; }

private:
    // Referencia a la malla de una funcion
    Grid* m_grid = nullptr;

    // Parametros de la textura del campo escalar
    GLuint m_fieldTexture = 0;
    int    m_width        = 512;
    int    m_height       = 512;

    // Numero de indices del EBO de la malla
    GLsizei m_numIndices = 0;

    // Parametros del contorno
    float m_numIsolines      = 12.0f;
    float m_contourThickness = 0.03f;
    int   m_showContours     = 1;

    /**
     * @brief Crea la textura del campo escalar
     */
    void initTexture();
};

#endif