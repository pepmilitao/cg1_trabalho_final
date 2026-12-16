#pragma once

#include "general_utils/listmesh.hpp"
#include "shapes/triangle.hpp"

#include <cmath>
#include <memory>
#include <vector>

namespace cg {

class Box : public Triangle {
  public:
    // Metade das dimensões originais e eixos locais (acompanham as transformações)
    double half_x = 0.0;
    double half_y = 0.0;
    double half_z = 0.0;
    Vec3 center{0, 0, 0};
    Vec3 axis_x{1, 0, 0};
    Vec3 axis_y{0, 1, 0};
    Vec3 axis_z{0, 0, 1};

    // Tamanho (no mundo) de uma repetição da textura.
    // 0 = cada face mostra a imagem inteira; > 0 = a imagem se repete a cada tile_size.
    double tile_size = 0.0;

    const char* typeName() const override { return "Caixa"; }

    Box() = default;

    Box(double width, double height, double depth) {
        setDimensions(width, height, depth);
    }

    void setCenter(const Vec3& new_center) {
        for (auto& vertex : lm.vertices)
            vertex = vertex + new_center;

        center = center + new_center;

        setListMesh(lm);
    }

    void setTileSize(double size) {
        tile_size = size;
    }

    void setDimensions(double width, double height, double depth) {
        double x = width / 2.0;
        double y = height / 2.0;
        double z = depth / 2.0;

        half_x = x;
        half_y = y;
        half_z = z;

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

    bool uv(const Vec3& point, double& u, double& v) const override {
        if (half_x <= 0.0 || half_y <= 0.0 || half_z <= 0.0)
            return false;

        // Posição do ponto no sistema da caixa, normalizada para [-1, 1] em cada eixo
        Vec3 d = point - center;
        double sx = d.dot(axis_x) / axis_x.dot(axis_x) / half_x;
        double sy = d.dot(axis_y) / axis_y.dot(axis_y) / half_y;
        double sz = d.dot(axis_z) / axis_z.dot(axis_z) / half_z;

        double ax = std::abs(sx);
        double ay = std::abs(sy);
        double az = std::abs(sz);

        // Dimensões (na escala original) da face onde o ponto está
        double face_w, face_h;

        if (az >= ax && az >= ay) {
            // Faces frontal (+Z) e traseira (-Z)
            u = (sz > 0 ? sx + 1.0 : 1.0 - sx) / 2.0;
            v = (sy + 1.0) / 2.0;
            face_w = 2.0 * half_x;
            face_h = 2.0 * half_y;
        } else if (ax >= ay) {
            // Faces direita (+X) e esquerda (-X)
            u = (sx > 0 ? 1.0 - sz : sz + 1.0) / 2.0;
            v = (sy + 1.0) / 2.0;
            face_w = 2.0 * half_z;
            face_h = 2.0 * half_y;
        } else {
            // Faces superior (+Y) e inferior (-Y)
            u = (sx + 1.0) / 2.0;
            v = (sy > 0 ? 1.0 - sz : sz + 1.0) / 2.0;
            face_w = 2.0 * half_x;
            face_h = 2.0 * half_z;
        }

        // Com tile_size, a imagem mantém o mesmo tamanho em todas as faces e se repete
        if (tile_size > 0.0) {
            u *= face_w / tile_size;
            v *= face_h / tile_size;
        }

        return true;
    }

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Box>(*this);

        // Pivot the matrix around the box's center:
        //   M_pivoted = T(center) · matrix · T(-center)
        cg::Mat4 P = cg::Mat4::translation(center.x, center.y, center.z);
        cg::Mat4 P_inv = cg::Mat4::translation(-center.x, -center.y, -center.z);
        cg::Mat4 M_pivoted = P * matrix * P_inv;

        for (auto& vertex : result->lm.vertices) {
            vertex = M_pivoted.transform(vertex, 1.0);
        }

        // Center moves by the matrix's translation (scale/shear don't move it):
        result->center = M_pivoted.transform(center, 1.0);

        // Axes: directions, only the linear part applies (w = 0)
        result->axis_x = M_pivoted.transform(axis_x, 0.0);
        result->axis_y = M_pivoted.transform(axis_y, 0.0);
        result->axis_z = M_pivoted.transform(axis_z, 0.0);

        return result;
    }
};

} // namespace cg
