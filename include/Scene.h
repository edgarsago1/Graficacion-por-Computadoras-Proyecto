#ifndef SCENE_H
#define SCENE_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <vector>
#include <thread>
#include <chrono>
#include "WindowGL.h"
#include "ShaderProgram.h"

#include "Model.h"
#include "ModelOBJ.h"
#include "Ejes.h"
/**
 * @class Scene
 * @brief Clase para modelar una escena que contiene una ventana, un shaderprogram y un modelo
 */
class Scene
{
private:
    int m_currentModelIndex = 0;
    int m_renderMode = 0; // 0: Puntos, 1: Wireframe, 2: Superficie
    float m_rotX = 0.0f;
    float m_rotY = 0.0f;
    float m_rotationSpeed = 1.5f;
    /**
     * La ventana donde se crea la escena
     */
    WindowGL* m_window;

    /**
     * Vector que contiene los shaders para los diferentes modelos
     */
    std::vector<ShaderProgram*>  m_shaderPrograms;

    /**
     * Vector con los diferentes modelos
     */
    std::vector<Model*> m_models;

    Matrix4D m_view;
    Matrix4D m_projection;
    Ejes* m_ejes;
    /**
     * @brief Inicializacion
     */
    void init();

public:

    Scene(){
        init();
    }

    ~Scene(){
        for (auto shader : m_shaderPrograms) {
            delete shader;
        }
        for (auto model : m_models) {
            delete model;
        }
    }

    /**
     * @brief Ciclo de renderizado general
     */
    void render();

};
#endif
