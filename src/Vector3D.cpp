#include "Vector3D.h"
#include "Vector4D.h"
/** implementation of headers */
Vector3D::Vector3D(double d0, double d1, double d2)
{
    x = d0;
    y = d1;
    z = d2;
}

Vector3D::Vector3D() : Vector3D(0, 0, 0)
{
}

Vector3D::Vector3D(const double arr[3])
{
    x = arr[0];
    y = arr[1];
    z = arr[2];
}

Vector3D::Vector3D(const Vector3D &v) : Vector3D(v.x, v.y, v.z)
{
}

double Vector3D::norm() const
{
    return std::sqrt(x*x + y*y + z*z);
}

double Vector3D::dist(const Vector3D& v) const
{
    return (*this - v).norm();
}

Vector3D Vector3D::operator+(const Vector3D &v) const
{
    return Vector3D(v.x + x, v.y + y, v.z + z);
}


Vector3D Vector3D::operator-(const Vector3D &v) const
{
    return Vector3D(x - v.x, y - v.y, z - v.z);
}


Vector3D& Vector3D::operator+=(const Vector3D& v)
{
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
}

Vector3D& Vector3D::operator-=(const Vector3D& v)
{
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
}


Vector3D Vector3D::operator-() const
{
    return Vector3D(-x, -y, -z);
}


Vector3D Vector3D::operator*(double c) const
{
    return Vector3D(x * c, y * c, z * c);
}

Vector3D operator*(double c, const Vector3D &v)
{
    return v * c;
}

Vector3D Vector3D::operator/(double c) const
{
    if (c == 0)
        throw std::runtime_error("Division by zero");

    return Vector3D(x / c, y / c, z / c);
}

Vector3D& Vector3D::operator*=(double c)
{
    x *= c;
    y *= c;
    z *= c;
    return *this;
}

Vector3D& Vector3D::operator/=(double c)
{
    if (c == 0)
        throw std::runtime_error("Division by zero");

    x /= c;
    y /= c;
    z /= c;
    return *this;
}

double Vector3D::operator*(const Vector3D &v) const
{
    return (v.x) * (x) + (v.y) * (y) + (v.z) * (z);
}

double Vector3D::operator^(const Vector3D &v) const
{
    double n1 = norm();
    double n2 = v.norm();

    if (n1 == 0 || n2 == 0)
        throw std::runtime_error("Angle with zero vector");

    double cosTheta = ((*this) * v) / (n1 * n2);

    // Clamp for numerical stability
    if (cosTheta > 1) cosTheta = 1;
    if (cosTheta < -1) cosTheta = -1;

    return std::acos(cosTheta);
}

Vector3D& Vector3D::operator+=(const double c)
{
    x += c;
    y += c;
    z += c;
    return *this;
}

Vector3D& Vector3D::operator-=(const double c)
{
    x -= c;
    y -= c;
    z -= c;
    return *this;
}

double Vector3D::operator|(const Vector3D &v) const
{
    return this->dist(v);
}

std::ostream& operator<<(std::ostream& out, const Vector3D& v)
{
    return out << v.x << ' ' << v.y << ' ' << v.z;
}

std::istream& operator>>(std::istream& in, Vector3D& v)
{
    return in >> v[0] >> v[1] >> v[2];
}


bool Vector3D::operator==(const Vector3D& v) const
{
    const double eps = 1e-9;
    return std::abs(x - v.x) < eps &&
           std::abs(y - v.y) < eps &&
           std::abs(z - v.z) < eps;
}

double& Vector3D::operator[](std::size_t idx)
{
    if (idx > 2)
        throw std::out_of_range("Vector3D index out of range");

    return idx == 0 ? x : (idx == 1 ? y : z);
}


const double& Vector3D::operator[](std::size_t idx) const
{
    if (idx > 2)
        throw std::out_of_range("Vector3D index out of range");

    return idx == 0 ? x : (idx == 1 ? y : z);
}
Vector3D Vector3D::toCartesian(const Vector4D& v)
{
    if (std::abs(v[3]) < 1e-12)
        throw std::runtime_error("Invalid homogeneous coordinate");

    return Vector3D(v[0]/v[3], v[1]/v[3], v[2]/v[3]);
}
Vector3D Vector3D::cross(const Vector3D& v) const
{
    return Vector3D(
        y * v.z - z * v.y,
        z * v.x - x * v.z,
        x * v.y - y * v.x
    );
}