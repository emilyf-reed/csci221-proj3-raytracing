#include "render.hpp"

#include <cmath>
#include <fstream>
#include <optional>
#include <string>
#include <variant>
#include <vector>
#include "linear_algebra.hpp"
#include "ray.hpp"
#include "scene.hpp"

double const EPSILON = 0.000001;

double collision_sphere(Ray const& ray, Sphere const& sphere) {
    Vec3 center = sphere.get_center();
    double radius = sphere.get_radius();
    Vec3 oc = ray.p - center;  // deals with camera x center calculations
    double a = ray.d * ray.d;          // direction * direction
    double b = (2.0 * ray.d) * oc;   // 2 * direction * (point s - center point)
    double c = oc * oc - (radius * radius);  // (point s - center point) * (point s
                                          // - center point) - radius^2

    double discriminant = (b * b) - (4.0 * a * c);
    if (discriminant < 0.0) {
        return -1.0;  // No intersection
    }
    double root_offset = std::sqrt(discriminant);
    double sol1 = (-b + root_offset) / (2.0 * a);
    double sol2 = (-b - root_offset) / (2.0 * a);

    if (sol1 > 0.0 && sol2 <= 0.0) {
        //sol1 positive
        return sol1;
    } else if (sol1 <= 0.0 && sol2 > 0.0) {
        //sol2 positive
        return sol2;
    } else if (sol1 > 0.0 && sol2 > 0.0) {
        // both positive
        return std::min(sol1, sol2);
    } else {
        // both negative
        return -1.0;
    }
}

double collision_plane(Ray const& ray, Plane const& plane) {
    Vec3 point = plane.get_point();
    Vec3 normal = plane.get_normal();
    double denom = ray.d * normal;
    if (std::abs(denom) < EPSILON) {
        return -1.0;
    }

    double t = ((point - ray.p) * normal) / denom;
    return t;
}

double collision(Ray const& ray, Shape const& shape) {
    if (std::holds_alternative<Sphere>(shape.base)) {
        Sphere const& sphere = std::get<Sphere>(shape.base);
        return collision_sphere(ray, sphere);
    } else {
        Plane const& plane = std::get<Plane>(shape.base);
        return collision_plane(ray, plane);
    }
}

Renderer::Renderer(Scene const& scene_): scene{scene_} {
    pixels.reserve(scene_.width * scene_.height);
}

std::vector<Vec3> const& Renderer::render() {
    if (pixels.size() > 0) {
        return pixels;
    }
    unsigned int width = scene.width;
    unsigned int height = scene.height;
    Ray camera_ray = Ray{scene.camera_pos, Vec3::ZERO};
    for (unsigned int py = 0; py < height; py++) {
        for (unsigned int px = 0; px < width; px++) {
            camera_ray.d.x = (double) px / width;
            camera_ray.d.y = 0;
            camera_ray.d.z = (double) (height - py) / width;
            camera_ray.d -= camera_ray.p;
            Vec3 color = trace_ray(camera_ray, scene.max_reflections);
            pixels.push_back(color);
        }
    }
    return pixels;
}

int clamp_to_color(double val) {
    if (val < 0) {
        val = 0;
    }
    if (val > 255) {
        val = 255;
    }
    return (int)val;
}

void Renderer::write_to_file(std::string const& file_name) const {
    unsigned int width = scene.width;
    unsigned int height = scene.height;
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
};

unsigned int Renderer::get_width() const {
    return scene.width;
}
unsigned int Renderer::get_height() const {
    return scene.height;
}

Vec3 Renderer::trace_ray(Ray const& ray, int reflections_left) const {
    std::vector<Shape> const& shapes = scene.get_shapes();
    std::optional<Shape> closest_shape{};
    double lowest_t{};
    for (Shape const& shape : shapes) {
        double t = collision(ray, shape);
        if (t < 0) {
            continue;
        }
        if (!closest_shape || t < lowest_t) {
            closest_shape = shape;
            lowest_t = t;
        }
    }
    if (!closest_shape) {
        // no collisions, return background
        return scene.background_color;
    }
    Vec3 intersection_pos = ray.at_time(lowest_t);
    return light(ray, closest_shape.value(), intersection_pos, reflections_left);
}

Vec3 Renderer::light(Ray const& ray, Shape const& shape, Vec3 const& intersection_pos, int reflections_left) const {
    double refl = shape.mat.get_reflectivity();
    Vec3 color = shape.mat.get_color();
    Vec3 intersection_normal;
    if (std::holds_alternative<Sphere>(shape.base)) {
        Sphere const& sphere = std::get<Sphere>(shape.base);
        intersection_normal = intersection_pos - sphere.get_center();
        intersection_normal = intersection_normal.normalized();
    } else {
        Plane const& plane = std::get<Plane>(shape.base);
        intersection_normal = plane.get_normal();
    }
    // normalized vector from intersection to light
    Vec3 to_light = scene.light_pos - intersection_pos;
    double dist_to_light = to_light.norm();
    to_light = to_light.normalized();

    // ambient lighting
    double ambient = scene.ambient_factor * (1 - refl);
    Vec3 ambient_light = ambient * color;

    // checking if there is a shadow
    Ray shadow_ray(intersection_pos + intersection_normal * EPSILON, to_light);
    bool in_shadow = false;
    for (Shape const& other_shape : scene.get_shapes()) { 
        double t = collision(shadow_ray, other_shape);
        if (t > 0 && t < dist_to_light) {
            in_shadow = true;
            break;
        }
    }

    // diffuse lighting, cannot be negative :)
    Vec3 diffuse_light = Vec3::ZERO;
    Vec3 specular_light = Vec3::ZERO;

     if (!in_shadow) {
    // diffuse / specular lighting (if no shadow)
    double diffuse_val = std::max(intersection_normal * to_light, 0.0);
    diffuse_light = (1 - ambient) * (1 - refl) * diffuse_val * color;
    Vec3 view_dir = (-ray.d).normalized();
    Vec3 half = (to_light + view_dir).normalized();
    double specular_val = std::max(intersection_normal * half, 0.0);
    specular_light =
        scene.specular_factor * std::pow(specular_val, scene.specular_exponent) * Vec3(255, 255, 255);
     }
    // reflections!
    Vec3 reflected_light = Vec3::ZERO;
    if (reflections_left > 0) {
        Ray reflected_ray = ray.reflected(intersection_pos, intersection_normal);
        // move slightly away from surface
        reflected_ray.p += reflected_ray.d * EPSILON;
        Vec3 reflected_color = trace_ray(reflected_ray, reflections_left - 1);
        reflected_light = (1 - ambient) * refl * reflected_color;
    }


    return ambient_light + diffuse_light + specular_light + reflected_light;
}
