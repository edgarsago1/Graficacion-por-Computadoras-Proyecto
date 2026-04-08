#ifndef EX1_MATRIX4D_H
#define EX1_MATRIX4D_H

#include "Vector4D.h"

/** a 4 dimentional matrix
 * Está clase representa una matriz de 4x4 con todas sus operaciones básicas
 * Además de las implementaciones de las transformaciones básicas, cámara y proyección para la práctica.
 * @author: Edgar Salgado
 */
class Matrix4D
{
public:

    /** Constructor por defecto, crea una matriz de ceros */
    Matrix4D();

    /** Constructor para crear una matriz diagonal con el número dado */
    explicit Matrix4D(double diag);

    /** Constructor para crear matriz a partir de cuatro vectores dados */
    Matrix4D(const Vector4D&, const Vector4D&, const Vector4D&, const Vector4D&);

    /** Getter para la i-ésima fila de esta matriz */
    Vector4D row(std::size_t i) const;

    /** Getter para la j-ésima columna de esta matriz */
    Vector4D column(std::size_t j) const;

    // Operadores 
    /** Operación de adición de esta matriz con otra dada */
    Matrix4D& operator+=(const Matrix4D&);

    /** Operación de substracción de esta matriz con otra dada */
    Matrix4D& operator-=(const Matrix4D&);

    /** Operación de multiplicación de esta matriz con un escalar dado */
    Matrix4D& operator*=(double);

    /** Operación de multiplicación de esta matriz con otra dada */
    Matrix4D& operator*=(const Matrix4D&);

    /** Operación de adición entre dos matrices dadas */
    Matrix4D operator+(const Matrix4D&) const;

    /** Operación de substracción entre dos matrices dadas */
    Matrix4D operator-(const Matrix4D&) const;

    /** Operación de multiplicación de dos matrices dadas */
    Matrix4D operator*(const Matrix4D&) const;
    
    /** Operación de multiplicación de una matriz dada con un vector dado */
    Vector4D operator*(const Vector4D&) const;

    /** Operadores de acceso a filas de la matriz (Para modificación) */
    Vector4D& operator[](std::size_t);

    /** Operadores de acceso a filas de la matriz (Para lectura) */
    const Vector4D& operator[](std::size_t) const;

    const double* data() const;

    // Transformaciones
    /** Aplica una transformación a esta matriz */
    static Matrix4D translation(double tx, double ty, double tz);

    /** Aplica una transformación de escala a esta matriz */
    static Matrix4D scale(double sx, double sy, double sz);

    /** Aplica una transformación de rotación alrededor del eje X a esta matriz */
    static Matrix4D rotationX(double angle);

    /** Aplica una transformación de rotación alrededor del eje Y a esta matriz */
    static Matrix4D rotationY(double angle);

    /** Aplica una transformación de rotación alrededor del eje Z a esta matriz */
    static Matrix4D rotationZ(double angle);

    // Cámara

    /** Aplica una transformación de vista (look-at) a esta matriz */
    static Matrix4D lookAt(const Vector3D& eye,
                           const Vector3D& center,
                           const Vector3D& up);

    //  Proyección

    /** Aplica una transformación de proyección ortográfica a esta matriz */
    static Matrix4D perspective(double fov, double aspect,
                                double near, double far);

    
private:
    Vector4D rows[4];
};

#endif