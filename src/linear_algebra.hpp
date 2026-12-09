#pragma once

class Vec3 {
public:
  // initialized later
  static Vec3 const ZERO;

  double x = 0;
  double y = 0;
  double z = 0;

  // get the norm / magnitude of a vector
  double norm() const;
  // copy a vector to a new, normalized vector
  Vec3 normalized() const;

  // ops on one vector
  friend Vec3 operator-(Vec3 const& a);

  // ops between two vectors
  friend Vec3& operator+=(Vec3& a, Vec3 const& b);
  friend Vec3 operator+(Vec3 const& a, Vec3 const& b);
  friend Vec3& operator-=(Vec3& a, Vec3 const& b);
  friend Vec3 operator-(Vec3 const& a, Vec3 const& b);
  // dot product
  friend double operator*(Vec3 const& a, Vec3 const& b);

  // ops on a vector and a number
  friend Vec3& operator*=(Vec3& a, double const& n);
  friend Vec3 operator*(Vec3 const& a, double const& n);
  friend Vec3 operator*(double const& n, Vec3 const& a);
  friend Vec3& operator/=(Vec3& a, double const& n);
  friend Vec3 operator/(Vec3 const& a, double const& n);

  // cross product!
  friend Vec3 cross(Vec3 const& a, Vec3 const& b);
  // project vec onto onto
  friend Vec3 proj(Vec3 const& vec, Vec3 const& onto);
};