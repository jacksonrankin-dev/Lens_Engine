#include "aabb.hpp"
#include "triangle.hpp"

#pragma once

class BVH {
    struct Node {
        AABB bounds;

        std::unique_ptr<Node> left_node;
        std::unique_ptr<Node> right_node;
    };

    std::unique_ptr<Node> root_node;
public:
    BVH(const std::vector<Triangle>& triangles) {}

    bool Hit(const Ray3& ray, HitRecord& hit) { return true; }
};
