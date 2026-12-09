#include <iostream>
#include <fstream>
#include "linear_algebra.hpp"
#include "rays.hpp"
#include "shapes.hpp"
#include "renderingandcollision.hpp"

int main(int, char**) {


    // width of your screen
    int width = 0;
    //length of your screen
    int height = 0;

    // position of your camera
    //Vec3 camera = {0, 0, 0};

    // position of your light source
    //Vec3 light = {0, 0, 0};

    // configuration values
    //double ambient = 0;
    //double specular =0;
    //double specular_power = 0;
    //int max_reflections = 0;
    //Vec3 background = {0, 0, 0};


    // TODO: add shapes in a way that the user can customize

    //TODO: hook it up to rendering
    Vec3** pixels = nullptr;
    // stuff which opens the file and writes in your parameters
    // change filename only
    std::ofstream file1;
    file1.open("scene_1.ppm");
    file1 << "P3" << std::endl;
    file1 << width;
    file1 << " ";
    file1 << height << std::endl;
    file1 << 255 << std::endl;
    for (int i = 0; i < width; i++){
        for (int j = 0; j < height; j++){
            file1 << pixels[i][j].x;
            file1 << pixels[i][j].y;
            file1 << pixels[i][j].z;
            file1 << " ";
        }
        file1 << std::endl;
    }
    file1.close();
  return 0;


}
