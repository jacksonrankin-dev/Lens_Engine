#pragma once

#include "hit_record.hpp"
#include "object.hpp"
#include "optic.hpp"
#include "optical_medium.hpp"
#include "vec3.hpp"

#include <cmath>
#include <vector>


struct Surface {
    // Attributes of a conic section
    double k_;         // Conic constant
    double R_;         // Radius of curvature
    double diameter_;  // Size of the lens
    bool isPlanar_;    // Denotes if the surface is planar or not.

    // Aspheric coefficients (can be empty)
    std::vector<double> alpha_coeffs_;

    // Calculate Sagitta
    double Sag(double p) {
        double sag = p * p / R_ / (1.0 + std::sqrt(1 - (1 + k_)*(p * p / R_ / R_)));

        if (alpha_coeffs_.empty()) {
            return sag;
        }

        if (!alpha_coeffs_.empty()) {
            for (int i = 0; i < alpha_coeffs_.size(); i++) {
                sag += alpha_coeffs_[i] * std::pow(p, 2 * i + 2);
            }
        }
        return sag;
    }

    // Calculate the derivative of Sagitta
    double SagDerivative(double p) {
        double sag_derivative = p / R_ / std::sqrt(1 - (1 + k_)*(p * p / R_ / R_));

        if (alpha_coeffs_.empty()) {
            return sag_derivative;
        }

        if (!alpha_coeffs_.empty()) {
            for (int i = 0; i < alpha_coeffs_.size(); i++) {
                sag_derivative += (2 * i + 2) * alpha_coeffs_[i] * std::pow(p, 2 * i + 1);
            }
        }
        return sag_derivative;
    }

    // Default constructor is planar
    Surface() {
        isPlanar_ = true;
    }

    // Parameterized constructor
    Surface(double k, double R) : k_(k), R_(R) {
        isPlanar_ = false;
    }
};

class LensGroup : public Optic, public Object {
public:
    std::vector<OpticalMedium> mediums_;
    std::vector<Surface> surfaces_;
    Vec3 nominal_axis_;

    LensGroup(
        std::vector<Surface>& surfaces,
        std::vector<OpticalMedium>& mediums,
        std::vector<double>& thicknesses,
        Vec3 nominal_axis)
         :  mediums_(mediums),
            surfaces_(surfaces),
            nominal_axis_(nominal_axis)
        {}

    bool Hit(const Ray3& ray, HitRecord& hit) override {


        return true;
    }

    Vec3 Sample() override {
        // Generate two random numbers [0.0, 1.0]
        double u1 = RandomDouble();
        double u2 = RandomDouble();

        // Finds the size of the first surface
        double radius = surfaces_[0].diameter_ / 2.0;

        // Calculate the radial portion
        double R = radius * std::sqrt(u1);

        // Calculate the polar portion
        double theta = 2 * std::numbers::pi * u2;

        // Convert to cartesian
        double right = R * std::cos(theta);
        double up    = R * std::sin(theta);

        // Return the coordinate in Optic-space
        return Vec3(right, 0.0, up);
    }
};
