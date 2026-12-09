#include "render.hpp"

#include <cmath>
#include <variant>
#include "linear_algebra.hpp"
#include "ray.hpp"
#include "scene.hpp"

Renderer::Renderer(Scene const& scene_, std::vector<Vec3>& pixels_): scene{scene_}, pixels{pixels_} { }

Vec3 Renderer::light(Ray const& ray, Shape const& shape, Vec3 const& intersection_pos, Vec3 const& intersection_normal) const {
    double refl = shape.mat.get_reflectivity();
    Vec3 color = shape.mat.get_color();
    // normalized vector from intersection to light
    Vec3 to_light = scene.light_pos - intersection_pos;
    to_light = to_light.normalized();

    // ambient lighting
    double ambient = scene.ambient_factor * (1 - refl);
    Vec3 colored_ambient_light = ambient * color;

    // diffuse lighting, cannot be negative :)
    double diffuse_val = std::max(intersection_normal * to_light, 0.0);
    Vec3 diffuse_light = (1 - ambient) *
                          (1 - refl) * diffuse_val *
                          color;

    
    // specular lighting
    Vec3 half = to_light + (1 / ray.d.norm()) * (-ray.d);
    half = half.normalized();
    double specular_val = std::max(intersection_normal * half, 0.0);
    Vec3 specular_light =
        scene.specular_factor * std::pow(specular_val, scene.specular_exponent) * Vec3(255, 255, 255);
    
    // reflections!
    // Ray reflected_ray = ray.bounce(intersection_normal);
    Vec3 reflected_light = (1 - ambient) *
                        refl *
                        Vec3::ZERO;
    return colored_ambient_light + diffuse_light + specular_light + reflected_light;
}

void rendering(Vec3 camera, Vec3 source, int width, int height, Shape shape,
               double ambient, double specular, double specular_power,
               Vec3** image) {
    Vec3 ideal_norm;
    double t;
    Vec3 sphere_center;
    double sphere_radius;

    Vec3 plane_point;
    Vec3 plane_normal;
    // simplifying crazy style because we only have spheres and planes right now
    if (holds_alternative<Sphere>(shape.base)) {
        Sphere sphere = std::get<Sphere>(shape.base);
        Vec3 sphere_center = sphere.get_center();
        double sphere_radius = sphere.get_radius();
    } else {
        Plane plane = std::get<Plane>(shape.base);
        Vec3 plane_point = plane.get_point();
        Vec3 plane_normal = plane.get_normal();
    }
    for (int a = 0; a < width; a++) {
        for (int b = 0; b < height; b++) {
            // location of some pixel in 3d space
            Vec3 position{double(a) / double(width), 0.0,
                          (height - b) / double(width)};
            Vec3 velocity = position - camera;  // vector is the camera
            Ray new_ray = Ray(position, velocity);
            // tracks the time the intersection occured

            if (holds_alternative<Sphere>(shape.base)) {
                t = collision_sphere(camera, velocity, sphere_center,
                                     sphere_radius);
            } else {
                t = collision_plane(camera, velocity, plane_point,
                                    plane_normal);
            }

            if (t < 0.0) {
                Vec3 pixel{0, 0, 0};

                image[a][b] = pixel;
            } else {
                // where was the ray when it intersected with the object
                new_ray.update_position(t);
                if (holds_alternative<Sphere>(shape.base)) {
                    Vec3 sphere_norm = (position - sphere_center);
                    sphere_norm = sphere_norm.normalized();
                    ideal_norm = sphere_norm;
                } else {
                    ideal_norm = plane_normal;
                }
                image[a][b] = light(new_ray, shape, ideal_norm, source, ambient,
                                    specular, specular_power);
            }
        }
    }
}

double collision_sphere(Vec3 const camera, Vec3 const ray, Vec3 const center,
                        double radius) {  // vector 1 is vector we are passing,
                                          // vector 2 is the point (just x & y)
    Vec3 oc = camera - center;  // deals with camera x center calculations
    int a = ray * ray;          // direction * direction
    int b = 2.0 * (ray * oc);   // 2 * direction * (point s - center point)
    int c = oc * oc * (radius * radius);  // (point s - center point) * (point s
                                          // - center point) - radius^2

    double discriminant = (b * b) - (4.0 * a * c);
    if (discriminant < 0.0) {
        return -1.0;  // No intersection
    }
    double sqrt_disc = std::sqrt(discriminant);
    double quadratic1 = -b + sqrt_disc;
    double quadratic2 = -b - sqrt_disc;

    if (quadratic1 <= 0.0 && quadratic2 <= 0.0) {
        return -1.0;
    } else {
        return fmax(quadratic1, quadratic2);
    }
}

double collision_plane(Vec3 camera, Vec3 ray, Vec3 plane_point,
                       Vec3 plane_normal) {
    double denom =
        ray *
        plane_normal;  // denominator of equation (direction x normal_vector)
    if (plane_point * ray < 1 * 10 ^ -6) {
        return -1.0;
    }

    double t = ((plane_point - camera) * plane_normal) / denom;

    // 3. Only count hits in front of the camera
    if (t >= 0.0) {
        return t;
    }
    return -1.0;  // Plane is behind the camera
}
// shapes

// def of sphere = (v - c)^2 = r^2

// s - point s

// t - time

// d - direction

// c - center

// r - radius
