#include "hit_record.hpp"
#include "material.hpp"
#include "ray3.hpp"
#include "srd.hpp"


#pragma once

class Lambertian : public Material {
public:
    SRD albedo_;
    Lambertian(const SRD& albedo) : albedo_(albedo) {}

    Ray3 Interaction(HitRecord& hit, Ray3 incident_ray) override
    {
        Vec3 direction = hit.normal_ + Vec3::RandomUnitVector();
        // If the direction is near zero, the direction is just the normal
        if (direction.NearZero()) direction = hit.normal_;

        return Ray3(hit.position_, direction, incident_ray.lambda_,
                    incident_ray.amplitude_ * albedo_.Sample(incident_ray.lambda_));
    }
};
