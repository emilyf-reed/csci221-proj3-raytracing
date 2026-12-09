#include "scene.hpp"

#include "linear_algebra.hpp"
#include <variant>

Material::Material(Vec3 const& color_, double reflectivity_): color{color_} {
  if (reflectivity_ < 0) {
    reflectivity = 0;
  } else if (reflectivity_ > 1) {
    reflectivity = 1;
  } else {
    reflectivity = reflectivity_;
  }
};

Vec3 const& Material::get_color() const {
  return color;
}

double Material::get_reflectivity() const {
  return reflectivity;
}

Sphere::Sphere(Vec3 const& center_, double radius_) : center{center_} {
  if (radius_ < 0) {
    radius = 0;
  } else {
    radius = radius_;
  }
}

Vec3 const& Sphere::get_center() const {
  return center;
}

double Sphere::get_radius() const {
  return radius;
}

Plane::Plane(Vec3 const& point_, Vec3 const& normal_) : point{point_} {
  normal = normal_.normalized();
}

Vec3 const& Plane::get_point() const {
  return point;
}

Vec3 const& Plane::get_normal() const {
  return normal;
}

void Scene::add_shape(Shape const& shape) {
  shapes.push_back(shape);
}

std::vector<Shape> const& Scene::get_shapes() const {
  return shapes;
}