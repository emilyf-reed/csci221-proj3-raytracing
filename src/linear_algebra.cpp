#include "linear_algebra.hpp"
#include <cmath>

// 2d vectors
Vec2 const Vec2::ZERO{};

constexpr double Vec2::norm() const {
  return std::sqrt(x * x + y * y);
}
constexpr Vec2 Vec2::normalized() const {
  return *this / norm();
}

constexpr Vec2 operator-(Vec2 const& a) {
  return a * (-1);
}

constexpr Vec2& operator+=(Vec2& a, Vec2 const& b) {
  a.x += b.x;
  a.y += b.y;
  return a;
}
constexpr Vec2 operator+(Vec2 const& a, Vec2 const& b) {
  Vec2 c = Vec2(a);
  return c += b;
}
constexpr Vec2& operator-=(Vec2& a, Vec2 const& b) {
  a.x -= b.x;
  a.y -= b.y;
  return a;
}
constexpr Vec2 operator-(Vec2 const& a, Vec2 const& b) {
  Vec2 c = Vec2(a);
  return c -= b;
}
constexpr double operator*(Vec2 const& a, Vec2 const& b) {
  return a.x * b.x + a.y * b.y;
}

constexpr Vec2& operator*=(Vec2& a, double const& n) {
  a.x *= n;
  a.y *= n;
  return a;
}
constexpr Vec2 operator*(Vec2 const& a, double const& n) {
  Vec2 c = Vec2(a);
  return c *= n;
}
constexpr Vec2& operator/=(Vec2& a, double const& n) {
  a.x /= n;
  a.y /= n;
  return a;
}
constexpr Vec2 operator/(Vec2 const& a, double const& n) {
  Vec2 c = Vec2(a);
  return c /= n;
}

// 3d vectors
Vec3 const Vec3::ZERO{};

constexpr double Vec3::norm() const {
  return std::sqrt(x * x + y * y + z * z);
}
constexpr Vec3 Vec3::normalized() const {
  return *this / norm();
}

constexpr Vec3 operator-(Vec3 const& a) {
  return a * (-1);
}

constexpr Vec3& operator+=(Vec3& a, Vec3 const& b) {
  a.x += b.x;
  a.y += b.y;
  a.z += b.z;
  return a;
}
constexpr Vec3 operator+(Vec3 const& a, Vec3 const& b) {
  Vec3 c = Vec3(a);
  return c += b;
}
constexpr Vec3& operator-=(Vec3& a, Vec3 const& b) {
  a.x -= b.x;
  a.y -= b.y;
  a.z -= b.z;
  return a;
}
constexpr Vec3 operator-(Vec3 const& a, Vec3 const& b) {
  Vec3 c = Vec3(a);
  return c -= b;
}
constexpr double operator*(Vec3 const& a, Vec3 const& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}

constexpr Vec3& operator*=(Vec3& a, double const& n) {
  a.x *= n;
  a.y *= n;
  a.z *= n;
  return a;
}
constexpr Vec3 operator*(Vec3 const& a, double const& n) {
  Vec3 c = Vec3(a);
  return c *= n;
}
constexpr Vec3& operator/=(Vec3& a, double const& n) {
  a.x /= n;
  a.y /= n;
  a.z /= n;
  return a;
}
constexpr Vec3 operator/(Vec3 const& a, double const& n) {
  Vec3 c = Vec3(a);
  return c /= n;
}

constexpr Vec3 cross(Vec3 const& a, Vec3 const& b) {
  return Vec3{
    a.y * b.z - a.z * b.y,
    a.z * b.x - a.x * b.z,
    a.x * b.y - a.y * b.x,
  };
}