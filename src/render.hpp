#pragma once

#include <vector>
#include "linear_algebra.hpp"
#include "ray.hpp"
#include "scene.hpp"

class Renderer {
public:
  Renderer(Scene const& scene);
  // render the scene
  std::vector<Vec3> const& render();
private:
  Scene scene;
  // colored pixels, indexed by x * height + y
  std::vector<Vec3> pixels;
  // traces a ray and gets its colors
  Vec3 trace_ray(Ray const& ray, int reflections_left) const;
  // given a collision, determines the color produced
  Vec3 light(Ray const& ray, Shape const& shape, Vec3 const& intersection_pos, int reflections_left) const;
};