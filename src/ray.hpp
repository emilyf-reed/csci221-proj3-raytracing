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
    Ray(Vec3 position = Vec3::ZERO, Vec3 velocity = Vec3::ZERO);

    // updates the position of a ray based on how long it has been moving
    void update_position(double time);

    // simulates a ray bouncing off of a wall
    void bounce(Vec3 normal);

    // use default constructor right now
    ~Ray() = default;

};