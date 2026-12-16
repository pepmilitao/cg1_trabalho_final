#pragma once

#include "general_utils/listmesh.hpp"
#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "shapes/plane.hpp"
#include "shapes/shape.hpp"

#include <cmath>
#include <memory>
namespace cg {
class Triangle : public Shape {
  public:
    ListMesh lm;

    const char* typeName() const override { return "Malha de triângulos"; }

    bool intercepts_triangle(Ray3D& ray, Interseption& interseption, Vec3& r1, Vec3& r2, Vec3& n,
                             Vec3& ponto_conhecido) {
        double area_triangulo = n.mag() * 0.5;
        n = n.norm();

        double bottom = ray.direction.dot(n);
        if (std::fabs(bottom) < 1e-12)
            return false;

        double t = (ponto_conhecido - ray.origin).dot(n) / bottom;
        if (t < 0)
            return false;

        interseption.point = ray.at(t);
        interseption.normal = n;
        interseption.t = t;

        Vec3 v = interseption.point - ponto_conhecido;

        Vec3 w1 = r2.cross(n) / (2.0 * area_triangulo);
        Vec3 w2 = n.cross(r1) / (2.0 * area_triangulo);

        double c1 = v.dot(w1);
        double c2 = v.dot(w2);
        double c3 = 1 - (c1 + c2);

        return c1 >= 0 and c2 >= 0 and c3 >= 0;
    }

    Triangle() = default;

    void setListMesh(const ListMesh& l) {
        lm = l;
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Interseption closest;
        closest.t = INFINITY;

        for (const auto& face : this->lm.faces) {
            Vec3 r1 = this->lm.vertices[face[1]] - this->lm.vertices[face[0]];
            Vec3 r2 = this->lm.vertices[face[2]] - this->lm.vertices[face[0]];
            Vec3 n = r1.cross(r2);

            if (n.mag() < 1e-12) // degenerate triangle — skip
                continue;

            if (n.dot(ray.direction) > 0) // back-face culling
                continue;

            Interseption candidate;
            if (this->intercepts_triangle(ray, candidate, r1, r2, n, this->lm.vertices[face[0]]) and
                candidate.t < closest.t) {
                closest = candidate;
            }
        }

        if (!std::isfinite(closest.t))
            return false;

        interseption = closest;
        return true;
    }

    // --- transformed: world-space vertices, pivot around the centroid ---
    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Triangle>(*this);

        if (lm.vertices.empty())
            return result;

        // Centroid — pivot for the transform
        cg::Vec3 center{0, 0, 0};
        for (const auto& v : lm.vertices)
            center = center + v;
        center = center / static_cast<double>(lm.vertices.size());

        // Pivot around the centroid: scale/shear/rotate/reflect deform around 'center',
        // translation still moves the triangle.
        cg::Mat4 P = cg::Mat4::translation(center.x, center.y, center.z);
        cg::Mat4 P_inv = cg::Mat4::translation(-center.x, -center.y, -center.z);
        cg::Mat4 M_pivoted = P * matrix * P_inv;

        for (auto& vertex : result->lm.vertices) {
            vertex = M_pivoted.transform(vertex, 1.0);
        }

        // inv_matrix is not used by Triangle (vertices are world-space, tested directly).
        // No need to update it.

        return result;
    }
};
} // namespace cg
