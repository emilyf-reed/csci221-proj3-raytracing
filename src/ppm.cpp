#include "ppm.hpp"

#include <fstream>
#include <string>
#include <vector>
#include "linear_algebra.hpp"

int clamp_to_color(double val) {
    if (val < 0) {
        val = 0;
    }
    if (val > 255) {
        val = 255;
    }
    return (int)val;
}

void pixels_to_file(std::vector<Vec3> const& pixels, std::string const& file_name, unsigned int width, unsigned int height) {
    std::ofstream file;
    file.open(file_name);
    file << "P3" << std::endl;
    file << width << " " << height << std::endl;
    file << 255 << std::endl;
    for (Vec3 const& pixel : pixels) {
        file << clamp_to_color(pixel.x) << " ";
        file << clamp_to_color(pixel.y) << " ";
        file << clamp_to_color(pixel.z) << " ";
        file << std::endl;
    }
    file.close();
}