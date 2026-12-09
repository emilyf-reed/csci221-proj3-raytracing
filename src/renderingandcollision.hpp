#pragma once
void rendering(Vec3 camera, Vec3 source, int width, int height, Shape shape, double ambient, double specular, double specular_power, Vec3** image);




double collision_sphere(Vec3 const camera, Vec3 const ray, Vec3 const center, double radius);


double collision_plane(Vec3 camera, Vec3 ray, Vec3 plane_point, Vec3 plane_normal);
