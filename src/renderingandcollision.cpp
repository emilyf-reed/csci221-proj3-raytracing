// very rough notes and has some different stuff, feel free to use what you like.

#include <cmath> // Required for sqrt()
#include <variant>
#include "linear_algebra.hpp"
#include "rays.hpp"
#include "shapes.hpp"
#include "renderingandcollision.hpp"



Vec3 light(Ray new_ray, Shape shape, Vec3 ideal_norm, Vec3 source, double ambient, double specular, double specular_power){
    // lighting model here
    double global_ambient = ambient * (1 - shape.mat.get_reflectivity());
    Vec3 sphere_ambient = global_ambient * shape.mat.get_color();
    // normalizes the light source
    Vec3 lt = source - new_ray.p;
    lt = lt.normalized();

    // double check this equation I do not think it's quite right
    Vec3 diffuse_val = ideal_norm * lt;
    if ((diffuse_val.x < 0) ||(diffuse_val.y <0)||(diffuse_val.z<0)){
        diffuse_val = Vec3::ZERO;
    }
    Vec3 sphere_diffuse = (1 - global_ambient) * (1 - shape.mat.get_reflectivity()) * diffuse_val* shape.mat.get_color();
    // this one too

    Vec3 half = lt + (1 / new_ray.d.norm()) * (-1 * new_ray.d);
    half = (1 / half.norm()) * half;
    Vec3 spec_val = ideal_norm * half;
    if ((spec_val.x < 0) ||(spec_val.y <0)||(spec_val.z<0)){
        spec_val = Vec3::ZERO;
    }
    Vec3 sphere_specular = specular * pow(spec_val, specular_power) * Vec3(255,255,255);
    Vec3 sphere_reflected = (1 - global_ambient) * shape.mat.get_reflectivity() * new_ray.bounce(ideal_norm);
    return sphere_ambient + sphere_diffuse + sphere_specular + sphere_reflected;
}

void rendering(Vec3 camera, Vec3 source, int width, int height, Shape shape, double ambient, double specular, double specular_power, Vec3** image) {
    Vec3 ideal_norm;
    double t;
    Vec3 sphere_center;
    double sphere_radius;

    Vec3 plane_point;
    Vec3 plane_normal;
    // simplifying crazy style because we only have spheres and planes right now
    if (holds_alternative<Sphere>(shape.base)){
        Sphere sphere = std::get<Sphere>(shape.base);
        Vec3 sphere_center = sphere.get_center();
        double sphere_radius = sphere.get_radius();
    }
    else{
        Plane plane = std::get<Plane>(shape.base);
        Vec3 plane_point = plane.get_point();
        Vec3 plane_normal = plane.get_normal();
    }
   for(int a = 0; a < width; a++) {
    for (int b = 0; b < height; b++) {
        // location of some pixel in 3d space
         Vec3 position{double(a) / double(width), 0.0, (height - b) / double(width)};
         Vec3 velocity = position - camera; // vector is the camera
         Ray new_ray = Ray(position, velocity);
           // tracks the time the intersection occured

           if (holds_alternative<Sphere>(shape.base)){
               t = collision_sphere(camera, velocity, sphere_center, sphere_radius);
           }
           else{
               t = collision_plane(camera, velocity, plane_point, plane_normal);
           }

    if (t < 0.0) {
        Vec3 pixel {0, 0 ,0};

        image[a][b] = pixel;
    } else {
        // where was the ray when it intersected with the object
            new_ray.update_position(t);
            if (holds_alternative<Sphere>(shape.base)){
                Vec3 sphere_norm = (position - sphere_center);
                sphere_norm = sphere_norm.normalized();
                ideal_norm = sphere_norm;
            }
            else{
                ideal_norm = plane_normal;
            }
            image[a][b] = light(new_ray, shape, ideal_norm, source, ambient, specular, specular_power);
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
        return fmax(quadratic1, quadratic2);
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
