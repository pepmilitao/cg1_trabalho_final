#pragma once
#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "shapes/plane.hpp"
#include "shapes/shape.hpp"
#include <cmath>
#include <memory>

namespace cg {
class Cilinder : public Shape {
  private:
    double radius = 0.0;
    Vec3 center_base{};
    Vec3 direction{0, 1, 0};
    Vec3 center_top{};
    double height = 0.0;
    bool is_base = false;
    bool is_top = false;
    bool cilindric_surface(Ray3D& ray, Interseption& interseption) {
        Vec3 s = ray.origin - center_base;

        Vec3 v = s - s.projection_normalized(direction);
        Vec3 w = ray.direction - ray.direction.projection_normalized(direction);

        double a = w.dot(w);
        double b = 2.0 * v.dot(w);
        double c = v.dot(v) - radius * radius;

        if (a < 1e-12)
            return false;

        double delta = b * b - 4.0 * a * c;

        if (delta < 0.0)
            return false;

        double sqrt_delta = std::sqrt(delta);

        double t1 = (-b - sqrt_delta) / (2.0 * a);
        double t2 = (-b + sqrt_delta) / (2.0 * a);

        double closest = INFINITY;
        Vec3 closest_point;

        for (double t : {t1, t2}) {
            if (t <= 1e-9)
                continue;

            Vec3 point = ray.at(t);

            double height_point = (point - center_base).dot(direction);

            if (height_point < 0.0 || height_point > height)
                continue;

            if (t < closest) {
                closest = t;
                closest_point = point;
            }
        }

        if (!std::isfinite(closest))
            return false;

        interseption.t = closest;
        interseption.point = closest_point;

        Vec3 sub = closest_point - center_base;
        interseption.normal = (sub - sub.projection_normalized(direction)).norm();

        return true;
    }
    bool base(Ray3D& ray, Interseption& interseption) {
        Plane base_plane;
        base_plane.setKnownPoint(center_base);
        base_plane.setNormal(-direction);
        base_plane.setColor(color);

        if (base_plane.intercepts(ray, interseption) &&
            (ray.at(interseption.t) - center_base).mag() <= radius) {
            interseption.normal = -direction;
            return true;
        }
        return false;
    }
    bool top(Ray3D& ray, Interseption& interseption) {
        Plane top_plane;
        top_plane.setKnownPoint(center_top);
        top_plane.setNormal(direction);
        top_plane.setColor(color);

        if (top_plane.intercepts(ray, interseption) &&
            (ray.at(interseption.t) - center_top).mag() <= radius) {
            interseption.normal = direction;
            return true;
        }
        return false;
    }

  public:
    Cilinder() = default;

    void setRadius(double r) {
        radius = r;
    }
    void setCenterBase(const Vec3& cb) {
        center_base = cb;
    }
    void setDirection(const Vec3& d) {
        direction = d.norm();
    }
    void setCenterTop(const Vec3& ct) {
        center_top = ct;
    }
    void setHeight(double h) {
        height = h;
    }
    void setIsBase(bool b) {
        is_base = b;
    }
    void setIsTop(bool t) {
        is_top = t;
    }

    void setColor(Color c) {
        this->color = c;
    }

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Interseption candidate;
        double closest = INFINITY;

        if (cilindric_surface(ray, candidate) && candidate.t < closest) {
            closest = candidate.t;
            interseption = candidate;
        }

        if (is_base && base(ray, candidate) && candidate.t > 1e-9 && candidate.t < closest) {
            closest = candidate.t;
            interseption = candidate;
        }

        if (is_top && top(ray, candidate) && candidate.t > 1e-9 && candidate.t < closest) {
            closest = candidate.t;
            interseption = candidate;
        }

        return std::isfinite(closest);
    }

    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Cilinder>(*this);

        result->center_base = matrix.transform(center_base, 1.0);
        result->center_top = matrix.transform(center_top, 1.0);
        result->direction = matrix.transform(direction, 0.0).norm();

        return result;
    }
};
} // namespace cg
