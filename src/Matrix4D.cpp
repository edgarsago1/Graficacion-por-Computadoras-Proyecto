#include "Matrix4D.h"

Matrix4D::Matrix4D()
{
    for (auto& r : rows)
        for (int i=0;i<4;i++)
            r[i]=0.0;
}

Matrix4D::Matrix4D(double d) : Matrix4D()
{
    for (int i=0;i<4;i++)
        rows[i][i]=d;
}

Matrix4D::Matrix4D(const Vector4D& r1,
                   const Vector4D& r2,
                   const Vector4D& r3,
                   const Vector4D& r4)
{
    rows[0]=r1; rows[1]=r2; rows[2]=r3; rows[3]=r4;
}

Vector4D Matrix4D::row(std::size_t i) const
{
    return rows[i];
}

Vector4D Matrix4D::column(std::size_t j) const
{
    return {rows[0][j], rows[1][j], rows[2][j], rows[3][j]};
}

Matrix4D& Matrix4D::operator+=(const Matrix4D& m)
{
    for(int i=0;i<4;i++) rows[i]+=m[i];
    return *this;
}

Matrix4D& Matrix4D::operator-=(const Matrix4D& m)
{
    for(int i=0;i<4;i++) rows[i]-=m[i];
    return *this;
}

Matrix4D& Matrix4D::operator*=(double c)
{
    for(auto& r:rows) r*=c;
    return *this;
}

Matrix4D Matrix4D::operator+(const Matrix4D& m) const
{
    Matrix4D r=*this; r+=m; return r;
}

Matrix4D Matrix4D::operator-(const Matrix4D& m) const
{
    Matrix4D r=*this; r-=m; return r;
}

Vector4D Matrix4D::operator*(const Vector4D& v) const
{
    return {
        rows[0]*v,
        rows[1]*v,
        rows[2]*v,
        rows[3]*v
    };
}

Matrix4D Matrix4D::operator*(const Matrix4D& m) const
{
    Matrix4D r;
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            r.rows[i][j] =
                rows[i][0]*m.rows[0][j] +
                rows[i][1]*m.rows[1][j] +
                rows[i][2]*m.rows[2][j] +
                rows[i][3]*m.rows[3][j];
    return r;
}

Matrix4D& Matrix4D::operator*=(const Matrix4D& m)
{
    *this = *this * m;
    return *this;
}

Vector4D& Matrix4D::operator[](std::size_t i)
{
    return rows[i];
}

const Vector4D& Matrix4D::operator[](std::size_t i) const
{
    return rows[i];
}
const double* Matrix4D::data() const
{
    return &rows[0][0]; // si está en memoria contigua
}
// Operaciones con Matrix4D
Matrix4D Matrix4D::translation(double tx, double ty, double tz)
{
    Matrix4D m(1.0);
    m[0][3] = tx;
    m[1][3] = ty;
    m[2][3] = tz;
    return m;
}
Matrix4D Matrix4D::scale(double sx, double sy, double sz)
{
    Matrix4D m;
    m[0][0] = sx;
    m[1][1] = sy;
    m[2][2] = sz;
    m[3][3] = 1.0;
    return m;
}
Matrix4D Matrix4D::rotationX(double angle)
{
    Matrix4D m(1.0);
    double c = std::cos(angle);
    double s = std::sin(angle);

    m[1][1] = c;
    m[1][2] = -s;
    m[2][1] = s;
    m[2][2] = c;

    return m;
}
Matrix4D Matrix4D::rotationY(double angle)
{
    Matrix4D m(1.0);
    double c = std::cos(angle);
    double s = std::sin(angle);

    m[0][0] = c;
    m[0][2] = s;
    m[2][0] = -s;
    m[2][2] = c;

    return m;
}
Matrix4D Matrix4D::rotationZ(double angle)
{
    Matrix4D m(1.0);
    double c = std::cos(angle);
    double s = std::sin(angle);

    m[0][0] = c;
    m[0][1] = -s;
    m[1][0] = s;
    m[1][1] = c;

    return m;
}
Matrix4D Matrix4D::lookAt(const Vector3D& eye, const Vector3D& center, const Vector3D& up)
{
    Vector3D f = (center - eye);
    f /= f.norm();

    Vector3D s = f.cross(up);
    s /= s.norm();

    Vector3D u = s.cross(f);

    Matrix4D m(1.0);

    m[0][0] = s[0]; m[0][1] = s[1]; m[0][2] = s[2];
    m[1][0] = u[0]; m[1][1] = u[1]; m[1][2] = u[2];
    m[2][0] = -f[0]; m[2][1] = -f[1]; m[2][2] = -f[2];

    m[0][3] = -s * eye;
    m[1][3] = -u * eye;
    m[2][3] =  f * eye;

    return m;
}
Matrix4D Matrix4D::perspective(double fov, double aspect, double near, double far)
{
    double f = 1.0 / std::tan(fov / 2.0);

    Matrix4D m;

    m[0][0] = f / aspect;
    m[1][1] = f;
    m[2][2] = (far + near) / (near - far);
    m[2][3] = (2 * far * near) / (near - far);
    m[3][2] = -1;

    return m;
}