#pragma once

#include <string>
#include <vector>
#include "linear_algebra.hpp"

// writes pixels to a file as ppm
void pixels_to_file(std::vector<Vec3> const& pixels, std::string const& file_name, unsigned int width, unsigned int height);