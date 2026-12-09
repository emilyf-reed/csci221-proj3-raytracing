#pragma once

#include <vector>
#include "linear_algebra.hpp"
#include "ray.hpp"
#include "scene.hpp"

class Renderer {
public:
  Renderer(Scene const& scene, std::vector<Vec3>& pixels);
  void render();
private:
  Scene scene;
  std::vector<Vec3>& pixels;
  Vec3 light(Ray const& ray, Shape const& shape, Vec3 const& intersection_pos, Vec3 const& intersection_normal) const;
};