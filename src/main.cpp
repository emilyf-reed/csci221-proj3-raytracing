#include <iostream>
#include <fstream>
#include "linear_algebra.hpp"
#include "ray.hpp"
#include "render.hpp"
#include "scene.hpp"

int main(int, char**) {

    Scene scene{};
    Shape plane = Shape{Plane{Vec3{1,2,3},Vec3{4,5,6}},Material{Vec3{1,2,3},1}};
    scene.add_shape(plane);
//     //TODO: hook it up to rendering
//     Vec3** pixels = nullptr;
//     // stuff which opens the file and writes in your parameters
//     // change filename only
//     std::ofstream file1;
//     file1.open("scene_1.ppm");
//     file1 << "P3" << std::endl;
//     file1 << width;
//     file1 << " ";
//     file1 << height << std::endl;
//     file1 << 255 << std::endl;
//     for (int i = 0; i < width; i++){
//         for (int j = 0; j < height; j++){
//             file1 << pixels[i][j].x;
//             file1 << pixels[i][j].y;
//             file1 << pixels[i][j].z;
//             file1 << " ";
//         }
//         file1 << std::endl;
//     }
//     file1.close();
//   return 0;


}
