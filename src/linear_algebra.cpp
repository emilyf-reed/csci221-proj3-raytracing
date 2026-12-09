#include "linear_algebra.hpp"

#include <cmath>

Vec3 const Vec3::ZERO{0, 0, 0};

double Vec3::norm() const {
  return std::sqrt(x * x + y * y + z * z);
}
Vec3 Vec3::normalized() const {
  return *this / norm();
}

Vec3 operator-(Vec3 const& a) {
  return a * (-1);
}

Vec3& operator+=(Vec3& a, Vec3 const& b) {
  a.x += b.x;
  a.y += b.y;
  a.z += b.z;
  return a;
}
Vec3 operator+(Vec3 const& a, Vec3 const& b) {
  Vec3 c = Vec3(a);
  return c += b;
}
Vec3& operator-=(Vec3& a, Vec3 const& b) {
  a.x -= b.x;
  a.y -= b.y;
  a.z -= b.z;
  return a;
}
Vec3 operator-(Vec3 const& a, Vec3 const& b) {
  Vec3 c = Vec3(a);
  return c -= b;
}
double operator*(Vec3 const& a, Vec3 const& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3& operator*=(Vec3& a, double const& n) {
  a.x *= n;
  a.y *= n;
  a.z *= n;
  return a;
}
Vec3 operator*(Vec3 const& a, double const& n) {
  Vec3 c = Vec3(a);
  return c *= n;
}
Vec3 operator*(double const& n, Vec3 const& a) {
  Vec3 c = Vec3(a);
  return c *= n;
}
Vec3& operator/=(Vec3& a, double const& n) {
  a.x /= n;
  a.y /= n;
  a.z /= n;
  return a;
}
Vec3 operator/(Vec3 const& a, double const& n) {
  Vec3 c = Vec3(a);
  return c /= n;
}

Vec3 cross(Vec3 const& a, Vec3 const& b) {
  return Vec3{
    a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x,
  };
}

Vec3 proj(Vec3 const& vec, Vec3 const& onto) {
  return ((vec * onto) / (onto * onto)) * onto;
}