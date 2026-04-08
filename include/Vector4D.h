#ifndef EX1_VECTOR4D_H
#define EX1_VECTOR4D_H

#include <iostream>
#include <cmath>
#include <stdexcept>
#include "Vector3D.h"
/** a 4 dimentional vector
 * Está clase representa un vector de 4 componentes con todas sus operaciones básicas
 * @author: Edgar Salgado
 */
class Vector4D
{
public:
    /** Constructor por defecto */
    Vector4D();

    /** Constructor con cuatro componentes */
    Vector4D(double x, double y, double z, double w);

    /** Constructor de copia */
    explicit Vector4D(const double arr[4]);

    // Operadores
    /** Obtiene la norma del vector */
    double norm() const;

    /** Obtiene la distancia al vector v */
    double dist(const Vector4D& v) const;

    /** Operador de adición de este vector con otro vector dado */
    Vector4D& operator+=(const Vector4D& v);

    /** Operador de substracción de este vector con otro vector dado */
    Vector4D& operator-=(const Vector4D& v);

    /** Operador de negación de este vector */
    Vector4D operator-() const;

    /** Operador de multiplicación de este vector con un escalar dado */
    Vector4D& operator*=(double c);

    /** Operador de división de este vector con un escalar dado */
    Vector4D& operator/=(double c);

    /** Operador de adición entre dos vectores dados */
    Vector4D operator+(const Vector4D& v) const;

    /** Operador de substracción entre dos vectores dados */
    Vector4D operator-(const Vector4D& v) const;

    /** Operador de multiplicación de un vector dado con un escalar dado */
    Vector4D operator*(double c) const;

    /** Operador de división de un vector dado con un escalar dado */
    Vector4D operator/(double c) const;

    /** Operador que multiplica dos vectores dados */
    double operator*(const Vector4D& v) const; 

    /** Operador de acceso a componentes del vector */
    double& operator[](std::size_t i);

    /** Operador de acceso a componentes del vector (Lectura) */
    const double& operator[](std::size_t i) const;
    /** Operador de comparación entre dos vectores dados */
    bool operator==(const Vector4D& v) const;

    /** Operador para toString del vector */
    friend std::ostream& operator<<(std::ostream&, const Vector4D&);

    /** Operador para construir un vector a partir de un stream */
    friend std::istream& operator>>(std::istream&, Vector4D&);
    
    /** Convierte un vector 3D a un vector 4D homogéneo */
    static Vector4D toHomogeneous(const Vector3D& v);

private:
    double x, y, z, w;
};

#endif //EX1_VECTOR4D_H