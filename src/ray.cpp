#include "ray.hpp"

#include "linear_algebra.hpp"

Ray::Ray(Vec3 position, Vec3 velocity){
    p = position;
    d = velocity;
}

// these do not compile, this is a pointer to self
// not a direct value, use arrow notation
// or align it with vectors to be copy-based
// void Ray::update_position(double time){
//     this.p = this.p + (this.d * time);
// }

// void Ray::bounce(Vec3 normal){
//     Vec3 new_velocity = this->d;
//     Vec3 proj_reflect = proj(this->d, normal);
//     new_velocity = new_velocity - (proj_reflect * 2.0);
//     this.d = new_velocity;
// }
