#include "object.hpp"
#include <algorithm>

struct Triangle : public Object
{
    // Triangle vertex locations
    Vec3 v0_;
    Vec3 v1_;
    Vec3 v2_;

    // Normal vector of the triangle
    Vec3 N_;

    // Material pointer
    std::shared_ptr<Material> mat_;

    Triangle(Vec3 v0, Vec3 v1, Vec3 v2,
             std::shared_ptr<Material> mat)
        : v0_(v0), v1_(v1), v2_(v2), mat_(mat)
    {
        N_ = (v1_ - v0_).Cross(v2_ - v0_).Normalize();
    }

    bool Hit(const Ray3& ray, HitRecord& hit) override {

        constexpr double epsilon = 1e-10;

        // Triangle edges
        Vec3 edge1 = v1_ - v0_;
        Vec3 edge2 = v2_ - v0_;

        // Cross product of ray direction and edge2
        Vec3 h = (ray.u_).Cross(edge2);

        // Determinant
        double a = edge1.Dot(h);

        // Reject parallel intersections
        if (std::abs(a) < epsilon) {
            return false;
        }

        double f = 1.0 / a;

        // Vector from first vertex to ray origin
        Vec3 s = ray.o_ - v0_;

        // Barycentric coordinate u
        double u = f * s.Dot(h);

        if (u < 0.0 || u > 1.0) {
            return false;
        }

        // Cross product for second barycentric coordinate
        Vec3 q = s.Cross(edge1);

        double v = f * ray.u_.Dot(q);

        if (v < 0.0 || u + v > 1.0) {
            return false;
        }

        // Distance along the ray
        double t = f * edge2.Dot(q);

        if (t <= epsilon) {
            return false;
        }

        Vec3 pos = ray.At(t);
        bool front_face = ray.u_.Dot(N_) < 0.0;
        Vec3 norm = front_face ? N_ : -N_;

        // Record intersection
        hit.distance_   = t;
        hit.position_   = pos;
        hit.normal_     = norm;
        hit.front_face_ = front_face;
        hit.mat_        = mat_;

        return true;
    }

    // Returns the minimum vector for an AABB
    Vec3 Min() {
        double x_min = std::min({v0_.x_, v1_.x_, v2_.x_});
        double y_min = std::min({v0_.y_, v1_.y_, v2_.y_});
        double z_min = std::min({v0_.z_, v1_.z_, v2_.z_});
        return Vec3(x_min, y_min, z_min);
    }

    // Returns the maximum vector for an AABB
    Vec3 Max() {
        double x_max = std::max({v0_.x_, v1_.x_, v2_.x_});
        double y_max = std::max({v0_.y_, v1_.y_, v2_.y_});
        double z_max = std::max({v0_.z_, v1_.z_, v2_.z_});
        return Vec3(x_max, y_max, z_max);
    }
};
