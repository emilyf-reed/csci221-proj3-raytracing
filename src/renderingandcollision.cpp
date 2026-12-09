// very rough notes and has some different stuff, feel free to use what you like.

#include <cmath> // Required for sqrt()
#include "linear_algebra.hpp"
#include "rays.hpp"
#include "shapes.hpp"
void rendering_sphere(Vec3 camera, Vec3 light, int width, int height, Shape sphere, double ambient, double specular, double specular_power, Vec3 image[][height]) {
    Vec3 sphere_center = sphere.base.get_center();
    double sphere_radius = sphere.base.get_radius();
   for(int a = 0; a < width; a++) {
    for (int b = 0; b < height; b++) {
        // location of some pixel in 3d space
         Vec3 position{double(a) / double(width), 0.0, (height - b) / double(width)};
         Vec3 velocity = position - camera; // vector is the camera
         Ray new_ray = Ray(position, velocity);
           // tracks the time the intersection occured
          double t = collision_sphere(camera, velocity, sphere_center, sphere_radius);
    if (t < 0.0) {
        Vec3 pixel {0, 0 ,0};

        image[a][b] = pixel;
    } else {
        // where was the ray when it intersected with the object
            new_ray.update_position(t);
            Vec3 sphere_norm = (position - sphere_center);
            sphere_norm = sphere_norm.normalized();
            // lighting model here
            double global_ambient = ambient * (1 - sphere.mat.get_reflectivity());
            Vec3 sphere_ambient = global_ambient * sphere.mat.get_color();
            // normalizes the light source
            Vec3 lt = light - t.p;
            lt = lt.normalized();

            // double check this equation I do not think it's quite right
            Vec3 sphere_diffuse = (1 - global_ambient) * (1 - sphere.mat.get_reflectivity()) * max(ZERO, lt * sphere_norm)* sphere.mat.get_color();
            // this one too

            Vec3 half = lt + (1 / new_ray.d.magnitude()) * (-1 * new_ray.d);
            half = (1 / half.magnitude()) * half;
            Vec3 sphere_specular = specular * pow(max(ZERO, half * sphere_norm), specular_power) * Vec3(255,255,255);
            Vec3 sphere_reflected = (1 - global_ambient) * sphere_mat.get_reflectivity() * new_ray.bounce(sphere_norm);
            Vec3 pixel = sphere_ambient + sphere_diffuse + sphere_specular + sphere_reflected;
            image[a][b] = pixel;
        }
    }
    }
}



double collision_sphere(Vec3 const camera, Vec3 const ray, Vec3 const center, double radius) { // vector 1 is vector we are passing, vector 2 is the point (just x & y)
    Vec3 oc = camera - center; // deals with camera x center calculations
    int a = ray * ray; // direction * direction
    int b = 2.0 * (ray * oc); // 2 * direction * (point s - center point)
    int c = oc * oc * (radius * radius); // (point s - center point) * (point s - center point) - radius^2

     double discriminant = (b * b) - (4.0 * a * c);
    if (discriminant < 0.0) {
        return -1.0; // No intersection
    }
    double sqrt_disc = std::sqrt(discriminant);
    double quadratic1 = -b + sqrt_disc;
    double quadratic2 = -b - sqrt_disc;

    if (quadratic1 <= 0.0 && quadratic2 <= 0.0){
        return -1.0;
    }
    else{
        return max(quadratic1, quadratic2);
    }
}

double collision_plane(Vec3 camera, Vec3 ray, Vec3 plane_point, Vec3 plane_normal) {
    double denom = ray * plane_normal; // denominator of equation (direction x normal_vector)
    if (plane_point * ray < 1 * 10^-6) {
        return -1.0;
    }

   double t = ((plane_point - camera) * plane_normal) / denom;

    // 3. Only count hits in front of the camera
    if (t >= 0.0) {
        return t;
    }
    return -1.0; // Plane is behind the camera
}
// shapes


// def of sphere = (v - c)^2 = r^2

// s - point s

// t - time

// d - direction

// c - center

// r - radius
