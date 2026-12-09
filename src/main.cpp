#include "linear_algebra.hpp"
#include "ray.hpp"
#include "render.hpp"
#include "scene.hpp"

int main(int, char**) {

    Scene scene{};
    scene.add_shape(Shape{
        Plane{Vec3{0,0,0}, Vec3{0,0,1}},
        Material{Vec3{255,255,255}, 0}
    });
    scene.add_shape(Shape{
        Sphere{Vec3{0.25, 0.45,0.4}, 0.4},
        Material{Vec3{255,0,0}, 0.3}
    });
    scene.add_shape(Shape{
        Sphere{Vec3{1,1,0.25}, 0.25},
        Material{Vec3{0,255,0}, 0}
    });
    scene.add_shape(Shape{
        Sphere{Vec3{0.8,0.3,0.15}, 0.1},
        Material{Vec3{0,0,255}, 0.7}
    });
    // additional properties can be found in scene.hpp
    scene.background_color = Vec3{100, 100, 200};
    
    Renderer render{scene};
    render.render();
    render.write_to_file("out.ppm");

    return 0;
}
