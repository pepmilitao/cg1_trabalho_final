#pragma once
#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "shapes/plane.hpp"
#include "shapes/shape.hpp"
#include <cmath>
#include <memory>
namespace cg {
class Cone : public Shape {
  public:
    double radius;
    Vec3 center_base;
    Vec3 direction;
    Vec3 vertice;
    double height;
    bool is_base;

    const char* typeName() const override { return "Cone"; }

    // Constructor: builds inv_matrix once from the initial placement.
    Cone(const Vec3& base, double radius, double height, const Vec3& direction,
         SurfaceProperties color)
        : Shape(color), radius(radius), center_base(base), direction(direction.norm()),
          height(height) {
        vertice = base + this->direction * height;
        is_base = false;

        // world → object: translate apex to origin, rotate apex→base to +y
        Vec3 axis = (center_base - vertice).norm();
        Vec3 target(0, 1, 0);

        Vec3 rot_axis = axis.cross(target);
        double cos_angle = axis.dot(target);

        Mat4 rotation = Mat4::identity();
        if (cos_angle < -0.999999) {
            Ray3D ray;
            ray.origin = Vec3(0, 0, 0);
            ray.direction = Vec3(1, 0, 0);
            rotation = Mat4::rotation_any(M_PI, ray);
        } else if (rot_axis.mag() > 1e-8) {
            Ray3D ray;
            ray.origin = Vec3(0, 0, 0);
            ray.direction = rot_axis.norm();
            double angle = std::acos(std::clamp(cos_angle, -1.0, 1.0));
            rotation = Mat4::rotation_any(-angle, ray);
        }

        inv_matrix = rotation * Mat4::translation(-vertice.x, -vertice.y, -vertice.z);
    }

    Cone() = default;

    // --- getters / setters ---
    void setRadius(double r) {
        radius = r;
    }
    void setCenterBase(const Vec3& cb) {
        center_base = cb;
    }
    void setDirection(const Vec3& d) {
        direction = d.norm();
    }
    void setVertice(const Vec3& v) {
        vertice = v;
    }
    void setHeight(double h) {
        height = h;
    }
    void setIsBase(bool b) {
        is_base = b;
    }

    // --- Lateral conical surface (object space: apex at origin, axis +y) ---
    bool conic_surface(Ray3D& ray, Interseption& interseption) {
        Vec3 o_o = inv_matrix.transform(ray.origin, 1.0);
        Vec3 d_o = inv_matrix.transform(ray.direction, 0.0);
        double k = radius / height;

        double a = d_o.x * d_o.x + d_o.z * d_o.z - k * k * d_o.y * d_o.y;
        double b = 2.0 * (o_o.x * d_o.x + o_o.z * d_o.z - k * k * o_o.y * d_o.y);
        double c = o_o.x * o_o.x + o_o.z * o_o.z - k * k * o_o.y * o_o.y;

        if (std::fabs(a) < 1e-12) {
            if (std::fabs(b) < 1e-12)
                return false;
            double t = -c / b;
            if (t < 0.0)
                return false;
            Vec3 p_o = o_o + t * d_o;
            if (p_o.y < 0.0 || p_o.y > height)
                return false;
            interseption.t = t;
            interseption.point = ray.origin + t * ray.direction;
            Vec3 g_o(p_o.x, -k * k * p_o.y, p_o.z);
            Vec3 n_w = inv_matrix.transpose().transform(g_o, 0.0).norm();
            if (n_w.dot(ray.direction) > 0.0)
                n_w = -n_w;
            interseption.normal = n_w;
            return true;
        }

        double delta = b * b - 4.0 * a * c;
        if (delta < 0.0)
            return false;
        double sq = sqrt(delta);
        double t1 = (-b - sq) / (2.0 * a);
        double t2 = (-b + sq) / (2.0 * a);

        double t_hit = -1.0;
        Vec3 p_hit_o(0, 0, 0);
        double ts[2] = {t1, t2};
        for (double t : ts) {
            if (t < 0.0)
                continue;
            Vec3 p_o = o_o + t * d_o;
            if (p_o.y >= 0.0 && p_o.y <= height) {
                t_hit = t;
                p_hit_o = p_o;
                break;
            }
        }
        if (t_hit < 0.0)
            return false;

        interseption.t = t_hit;
        interseption.point = ray.origin + t_hit * ray.direction;
        Vec3 g_o(p_hit_o.x, -k * k * p_hit_o.y, p_hit_o.z);
        Vec3 n_w = inv_matrix.transpose().transform(g_o, 0.0).norm();
        if (n_w.dot(ray.direction) > 0.0)
            n_w = -n_w;
        interseption.normal = n_w;
        return true;
    }

    // --- Base cap (object space: plane y = height, disk of radius 'radius') ---
    bool base(Ray3D& ray, Interseption& interseption) {
        if (!is_base)
            return false;
        Vec3 o_o = inv_matrix.transform(ray.origin, 1.0);
        Vec3 d_o = inv_matrix.transform(ray.direction, 0.0);

        if (std::fabs(d_o.y) < 1e-12)
            return false;
        double t = (height - o_o.y) / d_o.y;
        if (t < 0.0)
            return false;

        Vec3 p_o = o_o + t * d_o;
        if (p_o.x * p_o.x + p_o.z * p_o.z > radius * radius)
            return false;

        interseption.t = t;
        interseption.point = ray.origin + t * ray.direction;
        Vec3 g_o(0.0, 1.0, 0.0);
        Vec3 n_w = inv_matrix.transpose().transform(g_o, 0.0).norm();
        if (n_w.dot(ray.direction) > 0.0)
            n_w = -n_w;
        interseption.normal = n_w;
        return true;
    }

    // --- Intersection: no build_inv_matrix() here ---
    bool intercepts(Ray3D& ray, Interseption& interseption) override {
        Interseption int_sup;
        Interseption int_bas;
        if (!conic_surface(ray, int_sup))
            int_sup.t = INFINITY;
        if (!base(ray, int_bas))
            int_bas.t = INFINITY;

        if (!std::isfinite(int_sup.t) && !std::isfinite(int_bas.t))
            return false;

        double t = lowerNotNegative(int_sup.t, int_bas.t);
        if (t == int_sup.t)
            interseption = int_sup;
        else
            interseption = int_bas;
        return true;
    }

    // --- transformed: matrix is already inverted (world → object delta) ---
    // Compose: inv_new = inv_old · inv_delta
    std::shared_ptr<Shape> transformed(const Mat4& matrix) const override {
        auto result = std::make_shared<Cone>(*this);
        result->inv_matrix = matrix * this->inv_matrix; // ← matrix on the LEFT
        return result;
    }
};
} // namespace cg
