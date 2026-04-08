#ifndef MODELOBJ_H
#define MODELOBJ_H

#include "Model.h"
#include <vector>
#include <string>

class ModelOBJ : public Model {
private:

    std::string m_filepath;
    std::vector<GLfloat> m_vertexData; // Posición (x,y,z) + Color (r,g,b)
    std::vector<GLuint> m_indices;
    float m_autoScale = 1.0f;
    float m_centerX = 0.0f, m_centerY = 0.0f, m_centerZ = 0.0f;
    float m_minX, m_maxX, m_minY, m_maxY, m_minZ, m_maxZ;
    // Métodos obligatorios por la clase base Model
    void initGeometry() override;
    void init() override;

public:
    ModelOBJ(ShaderProgram* program, const std::string& filepath);

    // Implementaciones obligatorias
    void renderModel(const Matrix4D& view, const Matrix4D& projection) override;
    void updateModel(float deltaTime) override;
    void finish() override;
    // Método para actualizar la rotación del modelo.
    void updateRotation(float angleX, float angleY);
};

#endif
