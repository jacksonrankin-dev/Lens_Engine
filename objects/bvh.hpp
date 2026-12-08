#include "aabb.hpp"
#include "triangle.hpp"
//#include <algorithm>

#pragma once

class BVH {
    struct Node {
        AABB bounds;

        std::unique_ptr<Node> left_node;
        std::unique_ptr<Node> right_node;


        bool IsLeaf() const { return left_node == nullptr && right_node == nullptr; }
    };

    std::unique_ptr<Node> root_node;
public:
    BVH(const std::vector<Triangle>& triangles) {
        Vec3 abs_min;
        Vec3 abs_max;

        for (auto t : triangles) {

        }
    }

    bool Hit(const Ray3& ray, HitRecord& hit) { return true; }
};
