#include "Ejes.h"

// Definición de los vértices para los ejes X, Y, Z en el origen, con colores rojo, verde y azul respectivamente.
float Ejes::vertices[36] = {
    // Posición          // Color (R, G, B)
     0.0f, 0.0f, 0.0f,   1.0f, 0.0f, 0.0f, // Origen a X
     1.0f, 0.0f, 0.0f,   1.0f, 0.0f, 0.0f,

     0.0f, 0.0f, 0.0f,   0.0f, 1.0f, 0.0f, // Origen a Y
     0.0f, 1.0f, 0.0f,   0.0f, 1.0f, 0.0f,

     0.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f, // Origen a Z
     0.0f, 0.0f, 1.0f,   0.0f, 0.0f, 1.0f
};

Ejes::Ejes() : VAO(0), VBO(0) {}

Ejes::~Ejes() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

// Inicialización de los buffers para dibujar los ejes coordenados. 
void Ejes::init() {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

// Al ya tener los buffers inicializados, este método se encarga de configurar el shader con las matrices de vista y proyección, y luego dibujar los ejes usando GL_LINES (Aunque ele método de dibujo sea distinto)
void Ejes::draw(ShaderProgram* shader, const Matrix4D& view, const Matrix4D& projection) {
    shader->use();
    shader->setMat4x4("model", Matrix4D(1.0f));
    shader->setMat4x4("view", view);
    shader->setMat4x4("projection", projection);

    glBindVertexArray(VAO);
    glDrawArrays(GL_LINES, 0, 6);
    glBindVertexArray(0);
}
