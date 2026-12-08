
#include "material.hpp"
#include "optical_medium.hpp"

//#include <array>

#pragma once

class FrostedGlass : public Material {
public:
    //
    OpticalMedium glass_;
    double F_;  // Frosted coefficient

    double n1_;
    double n2_;

    // Default constructor, Borosilicate crown optical glass
    FrostedGlass(){}

    // Parameterized constructor
    FrostedGlass(OpticalMedium glass, double F) : glass_(glass), F_(F) {}

    void SetRefractiveIndeces(double n1, double n2) {
        n1_ = n1;
        n2_ = n2;
    }

    Ray3 Interaction(HitRecord& hit, Ray3 incident_ray) override {
        Vec3 normal = hit.normal_;
        Vec3 direction_i = incident_ray.u_;

        double lambda = incident_ray.lambda_;

        bool outside = hit.front_face_;

        double n1, n2;

        if (outside) {
            n1 = 1.0003;  // Index of refraction in air
            n2 = glass_.RefractiveIndex(lambda);  // Index of refraction in the material
        }

        if (!outside) {
            n1 = glass_.RefractiveIndex(lambda);  // Index of refraction in the material
            n2 = 1.0003;  // Index of refraction in air
        }

        double cos_theta1 = std::clamp(-(direction_i * normal), 0.0, 1.0);
        double sin_theta1 = std::sqrt(std::max(0.0, 1.0 - cos_theta1 * cos_theta1));

        double eta = n1 / n2;

        double sin_theta2 = eta * sin_theta1;

        Vec3 direction_r;

        if (sin_theta2 >= 1.0) {
            // Total internal reflection
            direction_r = direction_i - 2 * (direction_i * normal) * normal;

        } else {
            // Transmition
            double cos_theta2 = std::sqrt(std::max(0.0, 1.0 - sin_theta2 * sin_theta2));
            direction_r =  n1/n2 * direction_i + (n1/n2*cos_theta1 - cos_theta2) * normal;

            // Calculate the Fresnel reflectance.
            double F = FresnelReflectance(n1, n2, cos_theta1, cos_theta2);

            // Stochastically choose reflectance or transmission.
            if (RandomDouble() < F) {  // Reflectance with a probability F
                direction_r = direction_i - 2.0 * (direction_i * normal) * normal;
            } else {
                direction_r = eta * direction_i + (eta * cos_theta1 - cos_theta2) * normal;
            }
        }

        return Ray3(
            hit.position_,
            direction_r,
            incident_ray.lambda_,
            incident_ray.amplitude_
        );

    }
private:
    double FresnelReflectance(double n1, double n2, double cos_theta1, double cos_theta2) const {
        // Calculate the numerator and denomonator for the reflectance for s-polarized light
        double rs_numerator = n1 * cos_theta1 - n2 * cos_theta2;
        double rs_denomonator = n1 * cos_theta1 + n2 * cos_theta2;

        // Calculate the numerator and denomonator for the reflectance for p-polarized light
        double rp_numerator = n1 * cos_theta2 - n2 * cos_theta1;
        double rp_denomonator = n1 * cos_theta2 + n2 * cos_theta1;

        // Calculate the reflectance of s and p polarized light.
        double Rs = (rs_numerator / rs_denomonator) * (rs_numerator / rs_denomonator);
        double Rp = (rp_numerator / rp_denomonator) * (rp_numerator / rp_denomonator);

        // Return the Fresnel reflectance F = 1/2 (Rs + Rp)
        return 0.5 * (Rs + Rp);
    }
};
