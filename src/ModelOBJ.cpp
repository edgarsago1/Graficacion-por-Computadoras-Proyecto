#include "ModelOBJ.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <ctime>
#include <algorithm>

// Constructor que recibe el ShaderProgram y la ruta del archivo OBJ a cargar.
ModelOBJ::ModelOBJ(ShaderProgram* program, const std::string& filepath)
    : Model(program), m_filepath(filepath) {
    initGeometry();
    init();
}


// Preparar la geometría del modelo OBJ en algo que OpenGl pueda interpretar y usar.
void ModelOBJ::initGeometry() {
    std::ifstream file(m_filepath);
    if (!file.is_open()) return;

    int vertexCount = 0;
    int faceCount = 0;

    // Bounding Box, buscamos el mínimo y máximo en cada eje para luego calcular el centro y el tamaño del modelo, lo que nos permitirá escalarlo automáticamente para que se vea bien en la escena. 
    float minX = std::numeric_limits<float>::max(), maxX = std::numeric_limits<float>::lowest();
    float minY = std::numeric_limits<float>::max(), maxY = std::numeric_limits<float>::lowest();
    float minZ = std::numeric_limits<float>::max(), maxZ = std::numeric_limits<float>::lowest();

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") { // Vértice
            vertexCount++;
            float x, y, z;
            iss >> x >> y >> z;

            // Guardar posición. Cada línea dada del OBJ se convierte en 3 floats de posición.
            m_vertexData.push_back(x); m_vertexData.push_back(y); m_vertexData.push_back(z);

            // Color aleatorio por vértice. Para garantizar que cada vértice tenga un color distinto, generamos valores aleatorios entre 0.0 y 1.0 para r, g y b.
            m_vertexData.push_back(static_cast<float>(rand()) / RAND_MAX);
            m_vertexData.push_back(static_cast<float>(rand()) / RAND_MAX);
            m_vertexData.push_back(static_cast<float>(rand()) / RAND_MAX);

            // Actualizar Bounding Box
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
            if (z < minZ) minZ = z;
            if (z > maxZ) maxZ = z;

        } else if (prefix == "f") { // Cara
            faceCount++;
            std::string vData;
            while (iss >> vData) {
                size_t pos = vData.find('/');
                m_indices.push_back(std::stoi(vData.substr(0, pos)) - 1);
            }
        }
    }
    // Calcular el centro del Bounding Box
    float centerX = (minX + maxX) / 2.0f;
    float centerY = (minY + maxY) / 2.0f;
    float centerZ = (minZ + maxZ) / 2.0f;

    //  Calcular el tamaño de la caja en cada eje
    float sizeX = maxX - minX;
    float sizeY = maxY - minY;
    float sizeZ = maxZ - minZ;

    // Obtener la dimensión mayor para escalar uniformemente
    float maxDim = std::max(sizeX, std::max(sizeY, sizeZ));

    // Definir un factor de escala para que el modelo no sea ni gigante ni diminuto; en este caso, que la dimensión más grande mida siempre 2.0 unidades.
    m_autoScale = 2.0f / maxDim;

    // Ajustar la m_model_mat inicial
    Matrix4D translation = Matrix4D::translation(-centerX, -centerY, -centerZ);
    Matrix4D scale = Matrix4D::scale(m_autoScale, m_autoScale, m_autoScale);

    m_model_mat = scale * translation;
    // Desplegar info en terminal que se solicita en el proyecto: número de vértices, número de caras, y el Bounding Box del modelo (mínimo y máximo en cada eje).
    std::cout << "OBJ: " << m_filepath << "\nVertices: " << vertexCount << "\nCaras: " << faceCount << std::endl;
    std::cout << "Min: (" << minX << "," << minY << "," << minZ << ") Max: (" << maxX << "," << maxY << "," << maxZ << ")\n";
}

// Inicializamos buffers y atributos de vértice para nuestro modelo OBJ.
void ModelOBJ::init() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, m_vertexData.size() * sizeof(GLfloat), m_vertexData.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, m_indices.size() * sizeof(GLuint), m_indices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0); 
}

void ModelOBJ::renderModel(const Matrix4D& view, const Matrix4D& projection) {
    // Cómo en la práctica anterior, el shader espera que le pasemos las matrices de modelo, vista y proyección. 
    m_shaderProgram->use();
    m_shaderProgram->setMat4x4("model", m_model_mat);
    m_shaderProgram->setMat4x4("view", view);
    m_shaderProgram->setMat4x4("projection", projection);

    glBindVertexArray(VAO);
    // Dibujamos usando los índices del OBJ
    glDrawElements(GL_TRIANGLES, m_indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// Método para actualizar la rotación del modelo. Se llama desde el main cada frame, con los ángulos de rotación actualizados.
void ModelOBJ::updateRotation(float angleX, float angleY) {
  // Matriz para centrar el modelo en el origen
      Matrix4D centerTrans = Matrix4D::translation(-m_centerX, -m_centerY, -m_centerZ);
      // Matrices de rotación
      Matrix4D rotX = Matrix4D::rotationX(angleX);
      Matrix4D rotY = Matrix4D::rotationY(angleY);
      // Matriz de escala (Usando el valor guardado)
      Matrix4D sca = Matrix4D::scale(m_autoScale, m_autoScale, m_autoScale);
      // El orden correcto es: Escala * Rotación * TraslaciónAlOrigen
      m_model_mat = sca * rotX * rotY * centerTrans;
}

// Al reutilizar el mismo header de las prácticas anteriores, estos métodos quedaron como obligatorios por la clase base Model, aunque en este caso no los necesitamos para nada, así que los dejamos vacíos.
void ModelOBJ::updateModel(float deltaTime) {
}

void ModelOBJ::finish() {
}
