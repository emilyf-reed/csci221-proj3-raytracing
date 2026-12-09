#include "linear_algebra.hpp"
#include "ppm.hpp"
#include "ray.hpp"
#include "render.hpp"
#include "scene.hpp"

int main(int, char**) {

    Scene scene{};
    // todo move this somewhere else?
    // finish adding shapes??
    scene.add_shape(Shape{
        Plane{Vec3{0,0,0}, Vec3{0,0,1}},
        Material{Vec3{255, 255, 255}, 0.0}
    });
    Renderer render{scene};
    std::vector<Vec3> const& pixels = render.render();
    pixels_to_file(pixels, "out.ppm", scene.width, scene.height);

    return 0;
}
