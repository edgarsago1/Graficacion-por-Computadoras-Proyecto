#include "Vector4D.h"

Vector4D::Vector4D() : x(0), y(0), z(0), w(0) {}

Vector4D::Vector4D(double x, double y, double z, double w)
    : x(x), y(y), z(z), w(w) {}

Vector4D::Vector4D(const double arr[4])
{
    x = arr[0]; y = arr[1]; z = arr[2]; w = arr[3];
}

double Vector4D::norm() const
{
    return std::sqrt(x*x + y*y + z*z + w*w);
}

double Vector4D::dist(const Vector4D& v) const
{
    return (*this - v).norm();
}

Vector4D& Vector4D::operator+=(const Vector4D& v)
{
    x+=v.x; y+=v.y; z+=v.z; w+=v.w;
    return *this;
}

Vector4D& Vector4D::operator-=(const Vector4D& v)
{
    x-=v.x; y-=v.y; z-=v.z; w-=v.w;
    return *this;
}

Vector4D Vector4D::operator-() const
{
    return {-x, -y, -z, -w};
}

Vector4D& Vector4D::operator*=(double c)
{
    x*=c; y*=c; z*=c; w*=c;
    return *this;
}

Vector4D& Vector4D::operator/=(double c)
{
    if (std::abs(c) < 1e-12)
        throw std::runtime_error("Division by zero");
    x/=c; y/=c; z/=c; w/=c;
    return *this;
}

Vector4D Vector4D::operator+(const Vector4D& v) const
{
    return {x+v.x, y+v.y, z+v.z, w+v.w};
}

Vector4D Vector4D::operator-(const Vector4D& v) const
{
    return {x-v.x, y-v.y, z-v.z, w-v.w};
}

Vector4D Vector4D::operator*(double c) const
{
    return {x*c, y*c, z*c, w*c};
}

Vector4D Vector4D::operator/(double c) const
{
    if (std::abs(c) < 1e-12)
        throw std::runtime_error("Division by zero");
    return {x/c, y/c, z/c, w/c};
}

double Vector4D::operator*(const Vector4D& v) const
{
    return x*v.x + y*v.y + z*v.z + w*v.w;
}

double& Vector4D::operator[](std::size_t i)
{
    if (i>3) throw std::out_of_range("Vector4D index");
    return i==0?x:(i==1?y:(i==2?z:w));
}

const double& Vector4D::operator[](std::size_t i) const
{
    if (i>3) throw std::out_of_range("Vector4D index");
    return i==0?x:(i==1?y:(i==2?z:w));
}

bool Vector4D::operator==(const Vector4D& v) const
{
    double eps = 1e-9;
    return std::abs(x-v.x)<eps &&
           std::abs(y-v.y)<eps &&
           std::abs(z-v.z)<eps &&
           std::abs(w-v.w)<eps;
}

std::ostream& operator<<(std::ostream& out, const Vector4D& v)
{
    return out << v.x << " " << v.y << " " << v.z << " " << v.w;
}

std::istream& operator>>(std::istream& in, Vector4D& v)
{
    return in >> v.x >> v.y >> v.z >> v.w;
}
Vector4D Vector4D::toHomogeneous(const Vector3D& v)
{
    return Vector4D(v[0], v[1], v[2], 1.0);
}
