#pragma once

#include "hit_record.hpp"
#include "material.hpp"
#include "ray3.hpp"

class Object {
public:
    Object() {}

    virtual ~Object() = default;
    virtual bool Hit(const Ray3& ray, HitRecord& hit) = 0;
};
