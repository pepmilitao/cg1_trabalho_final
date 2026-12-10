#pragma once
#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "shapes/shape.hpp"
#include <memory>

namespace cg {
class Plane : public Shape {
  private:
    Vec3 normal;
    Vec3 known_point;

  public:
    Plane() = default;

    void setNormal(const Vec3& n) {
        normal = n;
    }
    void setKnownPoint(const Vec3& kp) {
        known_point = kp;
    }

    void setColor(SurfaceProperties c) {
        this->color = c;
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        double top = (known_point - ray.origin).dot(normal);
        double bottom = ray.direction.dot(normal);
        if (bottom == 0.0)
            return false;
        double t = top / bottom;
        if (t < 0)
            return false;
        interseption.point = ray.at(t);
        interseption.normal = normal;
        interseption.t = t;
        return true;
    }

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Plane>(*this);

        result->known_point = matrix.transform(known_point, 1.0);
        result->normal = matrix.transform(normal, 0.0).norm();

        return result;
    }
};
} // namespace cg
