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

    // Construtor sem argumentos
    Sphere() = default;

    // Setters para os atributos
    void setRadius(double r) {
        radius = r;
    }
    void setCenter(const Vec3& c) {
        center = c;
    }

    // Setter para a cor herdada da classe Shape
    void setColor(SurfaceProperties c) {
        this->color = c;
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Vec3 diff = ray.origin - center;
        double a = ray.direction.dot(ray.direction);
        double b = 2 * diff.dot(ray.direction);
        double c = diff.dot(diff) - radius * radius;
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
        interseption.normal = (interseption.point - center).norm();
        return true;
    }

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Sphere>(*this);

        result->center = matrix.transform(center, 1.0);

        return result;
    }
};
} // namespace cg
