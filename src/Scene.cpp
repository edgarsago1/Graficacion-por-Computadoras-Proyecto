#define _USE_MATH_DEFINES
#include <cmath>

#include "Scene.h"
#include <filesystem>
void Scene::init(){
    //Inicializacion de ventana
    m_window = new WindowGL();
    // Permitimos la profundidad para renderizar correctamente los modelos 3D y no tener caras superpuestas.
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    ShaderProgram* shader = new ShaderProgram("shaders/vertex_shader.glsl","shaders/frag_shader.glsl");
    m_shaderPrograms.push_back(shader);
    //Inicializacion de ejes para desplegar en la escena
    m_ejes = new Ejes();
    m_ejes->init();
    //Cargar modelos dinámicamente desde la carpeta "obj"
    std::cout << "Cargando OBJs, esto puede tomar un momento ..." << std::endl;
    std::string path = "obj";
    try {
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (entry.path().extension() == ".obj") {
                // Se crea el modelo y el propio constructor imprime la info en terminal 
                Model* newModel = new ModelOBJ(m_shaderPrograms[0], entry.path().string());
                m_models.push_back(newModel);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error accediendo a la carpeta obj: " << e.what() << std::endl;
    }
    // Uso de las implementaciones propias de las matrices de vista y proyección.
    //Matriz de vista View Matrix
    //Posicion de la camara, centro de atencion, vector perpendicular de la Cámara
    Vector3D eye(3.0, 1.0, 3.0);
    Vector3D center(0.0, 0.5, 0.0);
    Vector3D up(0.0, 1.0, 0.0);
    m_view = Matrix4D::lookAt(eye, center, up);
    //Matriz de projeccion
    double fov = 45.0 * M_PI / 180.0; // grados → radianes
    double aspect = m_window->getAspectRation();
    double near = 0.1;
    double far = 100.0;
    m_projection = Matrix4D::perspective(fov, aspect, near, far);
}

void Scene::render() {
    // Verificación de seguridad
    if (m_models.empty()) {
        std::cerr << "Error: No hay modelos cargados. Revisa la carpeta 'obj'." << std::endl;
        return;
    }

    std::cout << " Iniciando bucle de renderizado, esto puede tomar un momento ..." << std::endl;

    while (!glfwWindowShouldClose(m_window->getWindow())) {

        // Input de teclado para cambiar modelos
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_RIGHT) == GLFW_PRESS) {
            m_currentModelIndex = (m_currentModelIndex + 1) % m_models.size();
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
        }
        // Input de teclado para cambiar modos de visualización
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_1) == GLFW_PRESS) m_renderMode = 0;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_2) == GLFW_PRESS) m_renderMode = 1;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_3) == GLFW_PRESS) m_renderMode = 2;
        // Input de teclado para cambiar la rotación
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_A) == GLFW_PRESS) m_rotY -= m_rotationSpeed * 0.01f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_D) == GLFW_PRESS) m_rotY += m_rotationSpeed * 0.01f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_W) == GLFW_PRESS) m_rotX -= m_rotationSpeed * 0.01f;
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_S) == GLFW_PRESS) m_rotX += m_rotationSpeed * 0.01f;
        // Actualizar el modelo actual con los nuevos ángulos
        if (!m_models.empty()) {
          m_models[m_currentModelIndex]->updateRotation(m_rotX, m_rotY);
        }
        if (glfwGetKey(m_window->getWindow(), GLFW_KEY_R) == GLFW_PRESS) {
          m_rotX = 0.0f;
          m_rotY = 0.0f;
        }
        // Limpieza de pantalla
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Modos de visualización
        if (m_renderMode == 0) glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
        else if (m_renderMode == 1) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        // Dibujar los modelos con la configuración actual
        m_ejes->draw(m_shaderPrograms[0], m_view, m_projection);
        m_models[m_currentModelIndex]->renderModel(m_view, m_projection);
        m_models[m_currentModelIndex]->updateModel(0.01f); // Bajé la velocidad de rotación

        // Intercambio de buffers y eventos
        glfwSwapBuffers(m_window->getWindow());
        glfwPollEvents();
    }
}
