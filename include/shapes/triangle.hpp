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
  private:
    ListMesh lm;
    bool intercepts_triangle(Ray3D& ray, Interseption& interseption, std::vector<int> face) {
        // Parte 1: intersecção com plano do triângulo
        // Cálculo do vetor normal do triângulo
        Vec3 r1 = this->lm.vertices[face[1]] - this->lm.vertices[face[0]];
        Vec3 r2 = this->lm.vertices[face[2]] - this->lm.vertices[face[0]];
        Vec3 n = r1.cross(r2);

        // Back-face culling
        if (n.dot(ray.direction) >= 0)
            return false;

        double area_triangulo = n.mag() * 0.5;
        n = n.norm();

        // Criação do plano e intersecção
        Plane plano;
        plano.setKnownPoint(this->lm.vertices[face[0]]);
        plano.setNormal(n);
        plano.setColor(this->color);
        if (!plano.intercepts(ray, interseption))
            return false;

        // Parte 2: ponto dentro do plano
        // Vetor ponto de referência - ponto de intersecção
        Vec3 v = interseption.point - this->lm.vertices[face[0]];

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

  public:
    Triangle() = default;

    void setListMesh(const ListMesh& l) {
        lm = l;
    }
    void setColor(Color c) {
        this->color = c;
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        // TODO: iluminação interna
        Interseption closest;
        closest.t = INFINITY;
        for (auto face : this->lm.faces) {
            Interseption candidate;
            if (this->intercepts_triangle(ray, candidate, face) and candidate.t < closest.t) {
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
