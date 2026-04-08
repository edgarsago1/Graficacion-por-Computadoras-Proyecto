#include "Vector3D.h"

#ifndef EX1_MATRIX3D_H
#define EX1_MATRIX3D_H

/** a 3 dimentional matrix
 * Está clase representa una matriz de 3x3 con todas sus operaciones básicas
 * @author: Edgar Salgado
 */
class Matrix3D
{
public:

    /** Constructor por defecto, crea una matriz de ceros */
    Matrix3D();

    /** Constructor para crear una matriz diagonal con el número dado */
    explicit Matrix3D(double c);


    /** Constructor para crear matriz 9 números dados */
      Matrix3D(double a0,
               double a1,
               double a2,
               double a3,
               double a4,
               double a5,
               double a6,
               double a7,
               double a8);

    /** Constructor para crear matriz a partir de un array de 9 números */
    explicit Matrix3D(const double[9]);

    /** Constructor para crear matriz a partir de un array de 3x3 números */
    explicit Matrix3D(const double[3][3]);

    /** Constructor para crear matriz a partir de tres vectores dados */
    Matrix3D(const Vector3D&, const Vector3D&, const Vector3D&);

    /** Hacer una copia de una matriz dada */
    Matrix3D(const Matrix3D&) = default;

    //métodos de la clase:
    /** getter para la i-ésima fila de esta matriz */
    Vector3D row(std::size_t i) const;

    /** getter para la j-ésima columna de esta matriz */
    Vector3D column(std::size_t j) const;

    /** calcular la traza de esta matriz */
    double trace() const;

    /** calcular el determinante de esta matriz */
    double determinant() const;

    /** Operación de adición de esta matriz con otra dada */
    Matrix3D& operator+=(const Matrix3D &a);

    /** Operación de substracción de esta matriz con otra dada */
    Matrix3D& operator-=(const Matrix3D &a);

    /** Operación de multiplicación de esta matriz con otra dada */
    Matrix3D& operator*=(const Matrix3D &a);

    /** Operación de multiplicación de esta matriz con un número dado */
    Matrix3D& operator*=(double c);

    /** Operación de división de esta matriz con un número dado */
    Matrix3D& operator/=(double c);

    // Operaciones por defecto de la clase:
    /** return de la adición de dos matrices dadas */
    Matrix3D operator+(const Matrix3D &a) const;

    /** return de la substracción de dos matrices dadas */
    Matrix3D operator-(const Matrix3D &a) const;

    /** returnd de la multiplicación de esta matriz con un vector dado */
    Vector3D operator*(const Vector3D &v) const;

    /** return de la multiplicación de dos matrices dadas */
    Matrix3D operator*(const Matrix3D &) const ;

    /** Operación toString de la matriz */
    friend std::ostream &operator<<(std::ostream &out, const Matrix3D &v) ;

    /** Constructor de una matriz desde un flujo de entrada */
    friend std::istream &operator>>(std::istream &in, Matrix3D &v);

    /** Operación de asignación de una matriz a esta */
    Matrix3D& operator=(const Matrix3D&) = default;

    /** Operación de acceso a una fila de la matriz */
    Vector3D& operator[](std::size_t idx);

    /** Operación de acceso a una fila de la matriz (const) */
    Vector3D& at(std::size_t idx);

    /** Operación de acceso a una fila de la matriz por referencia */
    const Vector3D &operator[](std::size_t idx) const;

private:
    Vector3D rows[3];
};


#endif //EX1_MATRIX3D_H
