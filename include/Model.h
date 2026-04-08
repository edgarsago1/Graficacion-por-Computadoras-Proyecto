#ifndef MODEL_H
#define MODEL_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "ShaderProgram.h"
#include "Vector3D.h"
#include "Vector4D.h"
#include "Matrix4D.h"
/**
 * @class Model
 * @brief Modelo para ser derivado a distintas figuras/mallas
 */
class Model{

protected:

    /**
     * @brief shader para el modelo
     */
    ShaderProgram* m_shaderProgram;
    GLuint VAO, VBO, EBO;

    /**
     * @brief matriz del modelo
     */
    Matrix4D m_model_mat;

    /**
     * @brief Inicializa vertices
     */
    virtual void initGeometry() = 0; // Debe ser implementada por una derivada

    /**
     * @brief Inicializa buffers
     */
    virtual void init() = 0; // Debe ser implementada por una derivada


public:

    /**
     * @brief Constructor general para los modelos
     */
    Model(ShaderProgram* program)
        : m_shaderProgram{program}
        , VAO(0)
        , VBO(0)
        , EBO(0)
        , m_model_mat(1.0f)
    {

    }

    virtual ~Model(){
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
    }

    /**
     * @brief Utiliza el ShaderProgram para renderizar el modelo a partir de las matrices de projection y de vista
     * @param view Matriz de vista
     * @param projection Matriz de proyeccion
     */
    // Implementación de nuestra matriz de proyección y vista en el shader
    virtual void renderModel(const Matrix4D& view, const Matrix4D& projection) = 0;

    /**
     * @brief Aplica transformaciones o animaciones
     * @param deltaTime Referencia del tiempo transcurrido entre frames
     */
    virtual void updateModel(float deltaTime) = 0;

    /**
     * @brief Limpia recursos
     */
    virtual void finish() = 0;

    virtual void updateRotation(float angleX, float angleY) = 0; 
};

#endif
