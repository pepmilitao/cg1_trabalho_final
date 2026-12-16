#pragma once

#include "general_utils/mat4.hpp"
#include "scene_utils/interseption.hpp"
#include "scene_utils/ray.hpp"
#include "scene_utils/surface_properties.hpp"

#include <memory>

namespace cg {
class Shape {
  public:
    SurfaceProperties color;
    Mat4 inv_matrix;

    // Nome do tipo da forma, para mostrar na interface
    virtual const char* typeName() const {
        return "Objeto";
    }

    // Construtor padrão (sem argumentos) e construtor com cor
    Shape() = default;
    Shape(SurfaceProperties color) : color(color) {}
    virtual ~Shape() = default;

    // Setter de cor herdado por todas as formas derivadas
    void setColor(SurfaceProperties c) {
        this->color = c;
    }

    double lowerNotNegative(double t1, double t2) {
        if (t1 >= 0 and t2 >= 0)
            return t1 < t2 ? t1 : t2;
        if (t1 < 0)
            return t2 >= 0 ? t2 : -1.0;
        return t1;
    }

    // Coordenadas de textura (u, v) de um ponto da superfície.
    // Formas sem mapeamento de textura devolvem false.
    virtual bool uv(const Vec3& point, double& u, double& v) const {
        return false;
    }

    virtual bool intercepts(Ray3D& ray, Interseption& interseption) = 0;
    virtual std::shared_ptr<Shape> transformed(const Mat4& matrix) const = 0;
};
} // namespace cg
