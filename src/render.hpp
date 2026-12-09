#pragma once

#include <string>
#include <vector>
#include "linear_algebra.hpp"
#include "ray.hpp"
#include "scene.hpp"

class Renderer {
public:
  Renderer(Scene const& scene);
  // render the scene
  std::vector<Vec3> const& render();
  // writes the rendered scene to 
  void write_to_file(std::string const& file_name) const;
  // get the width and the height of the scene, for rendering
  unsigned int get_width() const;
  unsigned int get_height() const;
private:
  Scene scene;
  // colored pixels, indexed by x * height + y
  std::vector<Vec3> pixels;
  // traces a ray and gets its colors
  Vec3 trace_ray(Ray const& ray, int reflections_left) const;
  // given a collision, determines the color produced
  Vec3 light(Ray const& ray, Shape const& shape, Vec3 const& intersection_pos, int reflections_left) const;
};