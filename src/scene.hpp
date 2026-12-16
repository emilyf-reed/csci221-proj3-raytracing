#pragma once

#include "linear_algebra.hpp"
#include <variant>
#include <vector>

class Material {
public:
  Material(Vec3 const& color, double reflectivity);
  Vec3 const& get_color() const;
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
  Sphere(Vec3 const& center, double radius);
  Vec3 const& get_center() const;
  double get_radius() const;
private:
  Vec3 center;
  // must be positive
  // enforced by constructor
  double radius;
};

class Plane {
public:
  Plane(Vec3 const& point, Vec3 const& normal);
  Vec3 const& get_point() const;
  Vec3 const& get_normal() const;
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

class Scene {
public:
  // image width in pixels
  unsigned int width = 512;
  // image height in pixels
  unsigned int height = 512;
  // camera position
  Vec3 camera_pos = Vec3{0.5, -1.0, 0.5};
  // global light position
  Vec3 light_pos = Vec3{0.0, -0.5, 1.0};
  // global ambient light factor
  double ambient_factor = 0.2;
  // global specular factor
  double specular_factor = 0.5;
  // global specular exponent
  double specular_exponent = 8;
  // maximum times a ray can reflect
  unsigned int max_reflections = 6;
  // background color in rgb
  Vec3 background_color = Vec3{135, 206, 235};
  // add a shape to the scene
  void add_shape(Shape const& shape);
  std::vector<Shape> const& get_shapes() const;
private:
  // shapes in the scene
  std::vector<Shape> shapes;
};
