#pragma once

#include "linear_algebra.hpp"

class Ray{
public:
    // position
    Vec3 p;
    // velocity
    Vec3 d;

    Ray() = delete;
    // constructs a ray from two vectors
    Ray(Vec3 const& position = Vec3::ZERO, Vec3 const& velocity = Vec3::ZERO);

    // updates the position of a ray based on how long it has been moving
    Vec3 at_time(double time) const;

    // simulates a ray bouncing off of a wall
    // make sure normal is actually normalized!
    Ray reflected(Vec3 const& pos, Vec3 const& normal) const;
};