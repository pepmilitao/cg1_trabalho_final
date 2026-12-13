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
  public:
    double radius;
    Vec3 center_base;
    Vec3 direction;
    Vec3 center_top;
    double height;
    bool is_base;
    bool is_top;
    bool cilindric_surface(Ray3D& ray, Interseption& interseption) {
        Vec3 s = ray.origin - center_base;
        Vec3 v = s - s.projection_normalized(direction);
        Vec3 w = ray.direction - ray.direction.projection_normalized(direction);
        double a = w.dot(w);
        double b = v.dot(w) * 2.0;
        double c = v.dot(v) - radius * radius;

        double delta = b * b - 4 * a * c;
        if (delta < 0.0)
            return false;
        double sqrt_delta = sqrt(delta);
        double t1 = (-b - sqrt_delta) / (2.0 * a);
        double t2 = (-b + sqrt_delta) / (2.0 * a);

        bool t1_possible = true;
        bool t2_possible = true;
        bool p1_in_surface = false;
        bool p2_in_surface = false;

        if (t1 < 0)
            t1_possible = false;
        if (t2 < 0)
            t2_possible = false;

        if (!t1_possible and !t2_possible)
            return false;

        Vec3 p1(0, 0, 0);
        Vec3 p2(0, 0, 0);
        if (t1_possible) {
            p1 = ray.at(t1);
            double height_p1 = (p1 - center_base).dot(direction);
            p1_in_surface = height_p1 >= 0.0 && height_p1 <= height;
        }
        if (t2_possible) {
            p2 = ray.at(t2);
            double height_p2 = (p2 - center_base).dot(direction);
            p2_in_surface = height_p2 >= 0.0 && height_p2 <= height;
        }

        if (!p1_in_surface and !p2_in_surface)
            return false;
        if (p1_in_surface and p2_in_surface) {
            double t = lowerNotNegative(t1, t2);
            interseption.t = t;
            if (t == t1) {
                interseption.point = p1;
            } else {
                interseption.point = p2;
            }
            Vec3 sub = interseption.point - center_base;
            interseption.normal = (sub - sub.projection_normalized(direction)).norm();
        } else if (p1_in_surface) {
            interseption.t = t1;
            interseption.point = p1;
            Vec3 sub = interseption.point - center_base;
            interseption.normal = (sub - sub.projection_normalized(direction)).norm();
        } else {
            interseption.t = t2;
            interseption.point = p2;
            Vec3 sub = interseption.point - center_base;
            interseption.normal = (sub - sub.projection_normalized(direction)).norm();
        }
        return true;
    }
    bool base(Ray3D& ray, Interseption& interseption) {
        Vec3 dir = direction.norm();

        Plane base_plane;
        base_plane.setKnownPoint(center_base);
        base_plane.setNormal(-dir);
        base_plane.setColor(color);

        if (!base_plane.intercepts(ray, interseption))
            return false;

        Vec3 diff = ray.at(interseption.t) - center_base;
        Vec3 radial = diff - dir * diff.dot(dir);

        if (radial.dot(radial) > radius * radius)
            return false;

        return true;
    }

    bool top(Ray3D& ray, Interseption& interseption) {
        Vec3 dir = direction.norm();

        Plane top_plane;
        top_plane.setKnownPoint(center_top);
        top_plane.setNormal(dir);
        top_plane.setColor(color);

        if (!top_plane.intercepts(ray, interseption))
            return false;

        Vec3 diff = ray.at(interseption.t) - center_top;
        Vec3 radial = diff - dir * diff.dot(dir);

        if (radial.dot(radial) > radius * radius)
            return false;

        return true;
    }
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

    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Interseption int_sup;
        Interseption int_bas;
        Interseption int_top;

        int_sup.t = INFINITY;
        int_bas.t = INFINITY;
        int_top.t = INFINITY;

        // Superfície cilíndrica
        if (!cilindric_surface(ray, int_sup))
            int_sup.t = INFINITY;

        // Base inferior
        if (!is_base || !base(ray, int_bas))
            int_bas.t = INFINITY;

        // Base superior
        if (!is_top || !top(ray, int_top))
            int_top.t = INFINITY;

        // Seleciona a interseção válida mais próxima
        double t = lowerNotNegative(int_sup.t, lowerNotNegative(int_bas.t, int_top.t));

        if (t == INFINITY)
            return false;

        if (t == int_sup.t)
            interseption = int_sup;
        else if (t == int_bas.t)
            interseption = int_bas;
        else
            interseption = int_top;

        return true;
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
