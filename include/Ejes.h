#ifndef EJES_H
#define EJES_H

#include <GL/glew.h>
#include "ShaderProgram.h"
#include "Matrix4D.h"

// Clase para representar los ejes coordenados en la escena, pequeña ayuda visual para entender la orientación de los modelos.
class Ejes {
private:
    GLuint VAO, VBO;
    static float vertices[36];

public:
    // Constructor, destructor, inicialización y método de dibujo
    Ejes();
    ~Ejes();
    void init();
    void draw(ShaderProgram* shader, const Matrix4D& view, const Matrix4D& projection);
};

#endif
