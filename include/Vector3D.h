#ifndef EX1_VECTOR3D_H
#define EX1_VECTOR3D_H
#include <cstddef>
#include <iostream>
#include <cmath>
#include <stdexcept>
// Declaración adelantada de Vector4D para no confundir al compilador con la inclusión circular entre Vector3D y Vector4D
class Vector4D; 

/** a 3 dimentional vector
 * Está clase representa un vector de 3 componentes con todas sus operaciones básicas
 * @author: Edgar Salgado
 */
class Vector3D
{
public:
    /** Constructor por defecto */
    Vector3D();

    /** Constructor con tres componentes */
    Vector3D(double d0, double d1, double d2);

    /** Constructor de copia */
    Vector3D(const Vector3D& v);

    /** Constructor a partir de un arreglo de tres componentes */
    explicit Vector3D(const double arr[3]);

    // Operadores
    /** Obtiene la norma del vector */
    double norm() const;

    /** Obtiene la distancia al vector v */
    double dist(const Vector3D& v) const;

    /** Operador de adición de este vector con otro vector dado */
    Vector3D& operator+=(const Vector3D& v);

    /** Operador de substracción de este vector con otro vector dado */
    Vector3D& operator-=(const Vector3D& v);

    /** Operador de adición de este vector con un escalar dado */
    Vector3D& operator+=(double c);
    
    /** Operador de substracción de este vector con un escalar dado */
    Vector3D& operator-=(double c);

    /** Operador de negación de este vector */
    Vector3D operator-() const;

    /** Operador de multiplicación de este vector con un escalar dado */
    Vector3D& operator*=(double c);

    /** Operador de división de este vector con un escalar dado */
    Vector3D& operator/=(double c);

    /** Operador de acceso a componentes del vector */
    double& operator[](std::size_t idx);

    /** Operador de acceso a componentes del vector (lectura) */
    const double& operator[](std::size_t idx) const;

    /** Operador de adición entre dos vectores dados */
    Vector3D operator+(const Vector3D& v) const;

    /** Operador de substracción entre dos vectores dados */
    Vector3D operator-(const Vector3D& v) const;

    /** Operador de multiplicación de un vector dado con un escalar dado */
    Vector3D operator*(double c) const;

    /** Operador de división de un vector dado con un escalar dado */
    Vector3D operator/(double c) const;

    /** Operador que da la distancia entre este vector y otro vector dado */
    double operator|(const Vector3D& v) const;

    /** Operador que multiplica dos vectores dados */
    double operator*(const Vector3D& v) const;

    /** Operador que da el ángulo entre este vector y otro vector dado */
    double operator^(const Vector3D& v) const;

    /** Operador de asignación por defecto */
    Vector3D& operator=(const Vector3D&) = default;

    /** Operador de comparación entre dos vectores dados */
    bool operator==(const Vector3D& v) const;

    /** Operador de multiplicación de un escalar dado con un vector dado */
    friend Vector3D operator*(double c, const Vector3D& v);

    /** Operador para toString del vector */
    friend std::ostream& operator<<(std::ostream& out, const Vector3D& v);

    /** Operador para construir un vector a partir de un stream */
    friend std::istream& operator>>(std::istream& in, Vector3D& v);

    /** Convierte un vector 4D homogeneo a un vector 3D en coordenadas cartesianas */
    static Vector3D toCartesian(const Vector4D& v);

    Vector3D cross(const Vector3D& v) const;
private:
    double x;
    double y;
    double z;
}; 
#endif //EX1_VECTOR3D_H