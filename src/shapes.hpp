#pragma once
#include "linear_algebra.hpp"
#include <variant>

class Material {
public:
  Material(Vec3 color, double reflectivity);
  Vec3 get_color() const;
  double get_reflectivity() const;
private:
  // values may be higher than 255
  // they will be clamped in the final rendering step
  Vec3 color;
  // should be between 0 and 1
  // enforced by constructor
  double reflectivity;
};

class Sphere {
public:
  Sphere(Vec3 center, double radius);
  Vec3 get_center() const;
  double get_radius() const;
private:
  Vec3 center;
  // must be positive
  // enforced by constructor
  double radius;
};

class Plane {
public:
  Plane(Vec3 point, Vec3 normal);
  Vec3 get_point() const;
  Vec3 get_normal() const;
private:
  Vec3 point;
  // must be normalized
  // enforced by constructor
  Vec3 normal;
};

using BaseShape = std::variant<Sphere, Plane>;

class Shape {
public:
  BaseShape base;
  Material mat;
};