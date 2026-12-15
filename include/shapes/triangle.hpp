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
    bool intercepts_triangle(Ray3D& ray, Interseption& interseption, Vec3& r1, Vec3& r2, Vec3& n,
                             Vec3& ponto_conhecido) {

        double area_triangulo = n.mag() * 0.5;
        n = n.norm();

        // Intersecção raio-plano feita aqui, sem criar um Plane temporário
        double bottom = ray.direction.dot(n);
        if (bottom == 0.0) return false;

        double t = (ponto_conhecido - ray.origin).dot(n) / bottom;
        if (t < 0) return false;

        interseption.point = ray.at(t);
        interseption.normal = n;
        interseption.t = t;

        // Parte 2: ponto dentro do plano
        // Vetor ponto de referência - ponto de intersecção
        Vec3 v = interseption.point - ponto_conhecido;

        // Pesos
        Vec3 w1 = r2.cross(n) / (2.0 * area_triangulo);
        Vec3 w2 = n.cross(r1) / (2.0 * area_triangulo);

        // Coordenadas baricêntricas
        double c1 = v.dot(w1);
        double c2 = v.dot(w2);
        double c3 = 1 - (c1 + c2);

        // Requisitos para pertencimento do ponto
        if (c1 >= 0 and c2 >= 0 and c3 >= 0)
            return true;
        return false;
    }

    Triangle() = default;

    void setListMesh(const ListMesh& l) {
        lm = l;
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Interseption closest;
        closest.t = INFINITY;
        for (const auto& face : this->lm.faces) {

            // Back-face culling
            Vec3 r1 = this->lm.vertices[face[1]] - this->lm.vertices[face[0]];
            Vec3 r2 = this->lm.vertices[face[2]] - this->lm.vertices[face[0]];
            Vec3 n = r1.cross(r2);
            if (n.dot(ray.direction) > 0)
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

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Triangle>(*this);

        for (auto& vertex : result->lm.vertices) {
            vertex = matrix.transform(vertex, 1.0);
        }

        return result;
    }
};
} // namespace cg
