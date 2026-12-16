#pragma once
#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "shapes/shape.hpp"
#include <cmath>
#include <memory>

namespace cg {
class Sphere : public Shape {
  public:
    double radius;
    Vec3 center;

    const char* typeName() const override { return "Esfera"; }

    // Construtor sem argumentos
    Sphere() = default;

    // Setters para os atributos
    void setRadius(double r) {
        radius = r;
    }
    void setCenter(const Vec3& c) {
        inv_matrix = Mat4::translation(-c.x, -c.y, -c.z);
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Vec3 o_o = inv_matrix.transform(ray.origin, 1.0);
        Vec3 d_o = inv_matrix.transform(ray.direction, 0.0);
        Ray3D ray_object(o_o, d_o);
        double a = d_o.dot(d_o);
        double b = 2.0 * (o_o.dot(d_o));
        double c = o_o.dot(o_o) - radius * radius;
        double delta = b * b - 4 * a * c;
        if (delta < 0.0)
            return false;

        double sqrt_delta = sqrt(delta);
        double t1 = (-b - sqrt_delta) / (2.0 * a);
        double t2 = (-b + sqrt_delta) / (2.0 * a);
        double t = lowerNotNegative(t1, t2);
        if (t < 0)
            return false;
        interseption.t = t;
        interseption.point = ray.at(interseption.t);
        // Gradiente da função
        Vec3 g = ray_object.at(interseption.t);
        interseption.normal = inv_matrix.transpose().transform(g, 0.0).norm();
        if (interseption.normal.dot(ray.direction) > 0.0f)
            interseption.normal = -interseption.normal; // face the incoming ray
        return true;
    }

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Sphere>(*this);

        result->inv_matrix = matrix * this->inv_matrix; // ← matrix on the LEFT

        return result;
    }
};
} // namespace cg
