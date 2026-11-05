#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <memory>

#include "material.hpp"
#include "object.hpp"
#include "ray3.hpp"
#include "triangle.hpp"

#pragma once

class OBJ : public Object
{
public:
    std::shared_ptr<Material> mat_;

    std::vector<Vec3> vertices_;
    std::vector<std::shared_ptr<Triangle>> triangles_;

    OBJ(std::string filepath, std::shared_ptr<Material> mat) : mat_(mat) {
        MakeOBJ(filepath);
    }

    // Checks if the OBJ is loaded
    void TestOBJ() {
        // Print how many vertices and triangles we have in the model
        std::cout << "Vertices: " << vertices_.size() << '\n';
        std::cout << "Triangles: " << triangles_.size() << '\n';
    }

    bool Hit(const Ray3& ray, HitRecord& hit) override {

        double closest_dist = std::numeric_limits<double>::infinity();
        bool has_hit = false;

        for (const auto& triangle : triangles_) {

            HitRecord temp_hit;

            if (triangle->Hit(ray, temp_hit) &&
                temp_hit.distance_ < closest_dist)
            {
                closest_dist = temp_hit.distance_;
                hit = temp_hit;
                has_hit = true;
            }
        }

        return has_hit;
    }

    void MakeOBJ(std::string filepath)  {
        // Try to open the file
        std::ifstream file(filepath);

        // If the file couldn't be opened,
        if (!file.is_open()) {
            std::cerr << "Error: Could not open the file." << std::endl;
            return;
        }

        // Create a string to hold the line currently being read
        std::string line;

        // Go line-by-line
        while (std::getline(file, line)) {
            std::istringstream stream(line);
            std::string type;
            stream >> type;

            // Read the vertices
            if (type == "v") {
                float x, y, z;
                stream >> x >> y >> z;

                vertices_.emplace_back(x, y, z);
            }

            // Read the polygons
            else if (type == "f") {
                std::vector<int> indices;
                std::string token;

                // Read all vertex indices
                while (stream >> token) {

                    // Extract the vertex index before the first '/'
                    size_t slash = token.find('/');

                    int index = std::stoi(token.substr(0, slash));

                    // OBJ uses 1-based indexing
                    indices.push_back(index - 1);
                }

                // Make sure we have at least 3 vertices
                if (indices.size() < 3) {
                    std::cerr << "Invalid face encountered.\n";
                    continue;
                }

                // Triangulate the polygon
                for (size_t i = 1; i + 1 < indices.size(); ++i) {

                    auto triangle = std::make_shared<Triangle>(
                        vertices_[indices[0]],
                        vertices_[indices[i]],
                        vertices_[indices[i + 1]],
                        mat_
                    );

                    triangles_.push_back(triangle);
                }
            }
        }
    }
};
