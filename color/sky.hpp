#pragma once

#include "ray3.hpp"

class Sky{
public:
    float T_;     // Turbidity factor
    Vec3 sundir_;  // Where the sun is in the sky with respect to the origin of the scene
    Vec3 zenith_;  // Where the top of the sky is

    /* Turbidity information
     * -------------------------------------------------------------------------
     *
     * The turbidity factor characterizes the aerosolized content of the air.
     *
     * T = 2 is clear and arctic-like
     * T = 3 is a clear sky in a temperate climate
     * T = 6 is a sky on a warm, humid day
     * T = 10 is beginning to be hazy
     * T = 50+ represents dense fog
     *
     */
    //
    Sky() : T_(3.0), sundir_(Vec3(1.0, 1.0, 1.0).Normalize()), zenith_(Vec3(0.0, 0.0, 1.0)) {}
    Sky(float T, Vec3 sundir, Vec3 zenith) : T_(T), sundir_(sundir), zenith_(zenith) {}

    double Gamma(Ray3& ray) { return ray.u_.AngleBetween(sundir_); }
    double Theta(Ray3& ray) { return ray.u_.AngleBetween(zenith_); }

    double Radiance(Ray3& ray) {
        // Calculates the important angles, gamma and theta
        double gamma = Gamma(ray);
        double theta = Theta(ray);

        //

        return 1.0;
    }


};
