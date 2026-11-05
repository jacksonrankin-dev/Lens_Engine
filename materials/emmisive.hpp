#include "hit_record.hpp"
#include "material.hpp"
#include "srd.hpp"


#pragma once

class Emmisive : public Material {
public:
    SRD emission_;
    double I_;
    Emmisive(const SRD& e, double I) : emission_(e), I_(I) {}

    double Emitted(const HitRecord&, double lambda) const override {
        return I_ * emission_.Sample(lambda);
    }

    Ray3 Interaction(HitRecord& hit, Ray3 incident_ray) override {
        // Absorb: zero amplitude signals the path to stop
        return Ray3(hit.position_, hit.normal_, incident_ray.lambda_, 0.0);
    }
};
