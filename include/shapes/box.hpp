#pragma once

#include "general_utils/listmesh.hpp"
#include "shapes/triangle.hpp"

#include <vector>

namespace cg {

class Box : public Triangle {
  public:
    Box() = default;

    Box(double width, double height, double depth) {
        setDimensions(width, height, depth);
    }

    void setCenter(const Vec3& center) {
        for (auto& vertex : lm.vertices)
            vertex = vertex + center;

        setListMesh(lm);
    }

    void setDimensions(double width, double height, double depth) {
        double x = width / 2.0;
        double y = height / 2.0;
        double z = depth / 2.0;

        std::vector<Vec3> vertices = {
            {-x, -y, -z}, // 0
            {x, -y, -z},  // 1
            {x, y, -z},   // 2
            {-x, y, -z},  // 3
            {-x, -y, z},  // 4
            {x, -y, z},   // 5
            {x, y, z},    // 6
            {-x, y, z}    // 7
        };

        std::vector<std::vector<int>> faces = {// Face traseira (-Z)
                                               {0, 2, 1},
                                               {0, 3, 2},

                                               // Face frontal (+Z)
                                               {4, 5, 6},
                                               {4, 6, 7},

                                               // Face esquerda (-X)
                                               {0, 4, 7},
                                               {0, 7, 3},

                                               // Face direita (+X)
                                               {1, 2, 6},
                                               {1, 6, 5},

                                               // Face inferior (-Y)
                                               {0, 1, 5},
                                               {0, 5, 4},

                                               // Face superior (+Y)
                                               {3, 7, 6},
                                               {3, 6, 2}};

        setListMesh(ListMesh(vertices, faces));
    }
};

} // namespace cg
