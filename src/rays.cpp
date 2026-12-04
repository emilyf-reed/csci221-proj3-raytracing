#include "linear_algebra.hpp"
#include "rays.hpp"

Ray::Ray(Vec3& position, Vec3& velocity){
    this.p = position;
    this.d = velocity;
}

void Ray::update_position(double time){
    this.p = this.p + (this.d * time);
}

void Ray::bounce(Vec3 normal){
    Vec3 new_velocity = this->d;
    Vec3 proj_reflect = proj(this->d, normal);
    new_velocity = new_velocity - (proj_reflect * 2.0);
    this.d = new_velocity;
}
