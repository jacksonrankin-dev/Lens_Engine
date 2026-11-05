
#include <memory>
#include <vector>

#include "camera.hpp"
#include "emmisive.hpp"
#include "lambertian.hpp"
#include "mirror.hpp"
#include "mat_list.hpp"
#include "obj.hpp"
#include "optic.hpp"
#include "plane.hpp"
#include "scene.hpp"
#include "sphere.hpp"
#include "srd.hpp"
#include "vec3.hpp"

int main() {
    // ************************************************ Front Standard *************************************************
    auto optic = std::make_shared<Pinhole>(0.0);
    FrontStandard front_standard(optic);

    // ************************************************* Rear Standard *************************************************
    double width = 36.0e-3;
    double height = 24.0e-3;

    int res_width = 300;

    RearStandard rear_standard(width, height, res_width);

    // ********************************************** Camera Construction **********************************************
    Vec3 pos(-100.0, -100.0, 30.0);
    Vec3 target(0.0, 0.0, 0.5);
    Vec3 up(0.0, 0.0, 1.0);

    double standard_separation = 25.0e-3;

    Camera cam(pos, target, up, front_standard, rear_standard, standard_separation);

    // Apply movements
    cam.front_standard_.SetMovements(0.0, 0.0, 0.0, 0.0, 0.0);
    cam.front_standard_.ApplyMovements();

    cam.rear_standard_.SetMovements(0.0, 0.0, 0.0, 0.0, 0.0);
    cam.rear_standard_.ApplyMovements();

    // ********************************************** Scene Construction ***********************************************
    std::vector<std::shared_ptr<Object>> objects;

    auto      p1 = std::make_shared<Plane>(Vec3(0.0, 0.0, -1.0),                       // Position
                                           Vec3(0.0, 0.0,  1.0),                       // Normal
                                           std::make_shared<Lambertian>(Neutral3_5));  // Material

    auto      s1 = std::make_shared<Sphere>(Vec3(-3.0, 0.0, 0.0),                 // Position
                                            1.0,                                  // Radius
                                            std::make_shared<Mirror>(1.0, 0.0));  // Material

    auto      s2 = std::make_shared<Sphere>(Vec3(0.0, -3.0, 0.0),  // Position
                                            1.0,                   // Radius
                                            N_SF11);               // Material

    auto      s3 = std::make_shared<Sphere>(Vec3(3.0, 0.0, 0.0),                  // Position
                                            1.0,                                  // Radius
                                            std::make_shared<Lambertian>(Blue));  // Material

    auto diffuse = std::make_shared<Sphere>(Vec3(100.0, 100.0, 10.0),                       // Position
                                            5.0,                                        // Radius
                                            std::make_shared<Emmisive>(White, 100.0));  // Material

    auto cube = std::make_shared<OBJ>("obj_files/cube.obj",       // Filepath
                                      std::make_shared<Lambertian>(White));  // Material
    cube->TestOBJ();

    //objects.push_back(p1);
    //objects.push_back(s1);
    //objects.push_back(s2);
    //objects.push_back(s3);
    objects.push_back(diffuse);

    objects.push_back(cube);

    // **************************************************** Render *****************************************************
    Scene scene(cam, objects, 50, 8, 100);

    scene.RenderImage("obj_test.ppm", 10);
}
