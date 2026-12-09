// very rough notes and has some different stuff, feel free to use what you like.

#include <cmath> // Required for sqrt()
#include "linear_algebra.hpp"
#include "rays.hpp"
void rendering(Vec3 camera, int width, int height, Vec3 sphere_center, double sphere_radius) {

   for(int a = 0; a < width; a++) {
    for (int b = 0; b < height; b++) {
         Vec3 p{double(a) / double(width), 0.0, (height - b) / double(width)};
           Vec3 ray = p - camera; // vector is the camera
          double t = collision_sphere(camera, ray, sphere_center, sphere_radius);
    if (t < 0.0) {
        Vec3 pixel {0, 0 ,0};
        // save pixel to image
    } else {
            Vec3 i = camera + ray * t;
            // lighting model here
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

    if (quadratic1 >= 0.0) {
        return 0.0;
    } if (quadratic2 >= 0.0){
        return 0.0;
    }
    return -1.0;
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