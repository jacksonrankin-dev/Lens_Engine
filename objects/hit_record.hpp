#pragma once

#include <memory>
#include "material.hpp"
#include "vec3.hpp"

class HitRecord {
public:
    double distance_ = 0.0;
    Vec3 position_;
    Vec3 normal_;
    bool front_face_ = true;
    std::shared_ptr<Material> mat_;

    HitRecord() = default;

};
