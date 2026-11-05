#pragma once

#include "vec3.hpp"
#include "ray3.hpp"

class AABB{
public:
    Vec3 min_;
    Vec3 max_;

    AABB(Vec3 min, Vec3 max) : min_(min), max_(max) {}

    // Code from https://www.scratchapixel.com/lessons/3d-basic-rendering/minimal-ray-tracer-rendering-simple-shapes//ray-box-intersection.html
    bool Hit(const Ray3 &ray, double t_min, double t_max)
    {
        float tmin = (min_.x_ - ray.o_.x_) / ray.u_.x_;
        float tmax = (max_.x_ - ray.o_.x_) / ray.u_.x_;

        if (tmin > tmax) std::swap(tmin, tmax);

        float tymin = (min_.y_ - ray.o_.y_) / ray.u_.y_;
        float tymax = (max_.y_ - ray.o_.y_) / ray.u_.y_;

        if (tymin > tymax) std::swap(tymin, tymax);

        if ((tmin > tymax) || (tymin > tmax))
            return false;

        if (tymin > tmin) tmin = tymin;
        if (tymax < tmax) tmax = tymax;

        float tzmin = (min_.z_ - ray.o_.z_) / ray.u_.z_;
        float tzmax = (max_.z_ - ray.o_.z_) / ray.u_.z_;

        if (tzmin > tzmax) std::swap(tzmin, tzmax);

        if ((tmin > tzmax) || (tzmin > tmax))
            return false;

        if (tzmin > tmin) tmin = tzmin;
        if (tzmax < tmax) tmax = tzmax;

        return true;
    }

};
