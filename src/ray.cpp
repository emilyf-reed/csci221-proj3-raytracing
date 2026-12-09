#include "ray.hpp"

#include "linear_algebra.hpp"

Ray::Ray(Vec3 const& position, Vec3 const& velocity) : p{position}, d{velocity} { }

Vec3 Ray::at_time(double time) const {
    return p + (d * time);
}

Ray Ray::reflected(Vec3 const& pos, Vec3 const& normal) const {
    Vec3 new_velocity = d - 2.0 * proj(d, normal);
    return Ray(pos, new_velocity);
}
