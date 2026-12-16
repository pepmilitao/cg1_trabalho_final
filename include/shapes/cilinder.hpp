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

    // Tamanho (no mundo) de uma repetição da textura.
    // 0 = cada face mostra a imagem inteira; > 0 = a imagem se repete a cada tile_size.
    double tile_size = 0.0;

    const char* typeName() const override { return "Cilindro"; }

    void setTileSize(double size) {
        tile_size = size;
    }

    bool uv(const Vec3& point, double& u, double& v) const override {
        if (height <= 0.0 || radius <= 0.0)
            return false;

        // Ponto no espaço do objeto: base na origem, eixo ao longo de +y
        Vec3 p = inv_matrix.transform(point, 1.0);

        constexpr double eps = 1e-4;
        const double two_pi = 2.0 * M_PI;

        if (p.y < eps || p.y > height - eps) {
            // Tampas: projeção planar do disco
            u = 0.5 + p.x / (2.0 * radius);
            v = 0.5 + p.z / (2.0 * radius);

            if (tile_size > 0.0) {
                u *= 2.0 * radius / tile_size;
                v *= 2.0 * radius / tile_size;
            }
        } else {
            // Superfície lateral: u = ângulo ao redor do eixo, v = altura
            u = 0.5 + std::atan2(p.z, p.x) / two_pi;
            v = p.y / height;

            if (tile_size > 0.0) {
                u *= two_pi * radius / tile_size;
                v *= height / tile_size;
            }
        }

        return true;
    }

    bool cilindric_surface(Ray3D& ray, Interseption& interseption) {
        // Ray to object space
        Vec3 o_o = inv_matrix.transform(ray.origin, 1.0);
        Vec3 d_o = inv_matrix.transform(ray.direction, 0.0);

        // In object space the cylinder is: base at origin, axis = +y, height along y.
        // Lateral surface: x² + z² = radius²  (circular in x-z plane, extruded along y)
        double a = d_o.x * d_o.x + d_o.z * d_o.z;
        double b = 2.0 * (o_o.x * d_o.x + o_o.z * d_o.z);
        double c = o_o.x * o_o.x + o_o.z * o_o.z - radius * radius;

        if (a < 1e-12)
            return false; // ray parallel to axis

        double delta = b * b - 4.0 * a * c;
        if (delta < 0.0)
            return false;

        double sqrt_delta = sqrt(delta);
        double t1 = (-b - sqrt_delta) / (2.0 * a);
        double t2 = (-b + sqrt_delta) / (2.0 * a);

        // Pick nearest non-negative root whose height along +y is within [0, height]
        double t_hit = -1.0;
        Vec3 p_hit_o(0, 0, 0);

        double ts[2] = {t1, t2};
        for (double t : ts) {
            if (t < 0.0)
                continue;
            Vec3 p_o = o_o + t * d_o;
            double h = p_o.y; // height along +y in object space
            if (h >= 0.0 && h <= height) {
                t_hit = t;
                p_hit_o = p_o;
                break;
            }
        }

        if (t_hit < 0.0)
            return false;

        interseption.t = t_hit;
        interseption.point = ray.origin + t_hit * ray.direction; // world space

        // Object-space gradient of x² + z² = radius²: (x, 0, z)
        Vec3 g_o(p_hit_o.x, 0.0, p_hit_o.z);

        Vec3 n_w = inv_matrix.transpose().transform(g_o, 0.0).norm();
        if (n_w.dot(ray.direction) > 0.0)
            n_w = -n_w;
        interseption.normal = n_w;

        return true;
    }

    bool base(Ray3D& ray, Interseption& interseption) {
        Vec3 o_o = inv_matrix.transform(ray.origin, 1.0);
        Vec3 d_o = inv_matrix.transform(ray.direction, 0.0);

        if (fabs(d_o.y) < 1e-12)
            return false;
        double t = -o_o.y / d_o.y;
        if (t < 0.0)
            return false;

        Vec3 p_o = o_o + t * d_o;
        if (p_o.x * p_o.x + p_o.z * p_o.z > radius * radius)
            return false;

        interseption.t = t;
        interseption.point = ray.origin + t * ray.direction;

        Vec3 g_o(0.0, -1.0, 0.0);
        Vec3 n_w = inv_matrix.transpose().transform(g_o, 0.0).norm();
        if (n_w.dot(ray.direction) > 0.0)
            n_w = -n_w;
        interseption.normal = n_w;
        return true;
    }

    bool top(Ray3D& ray, Interseption& interseption) {
        Vec3 o_o = inv_matrix.transform(ray.origin, 1.0);
        Vec3 d_o = inv_matrix.transform(ray.direction, 0.0);

        if (fabs(d_o.y) < 1e-12)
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

    Cilinder(const Vec3& base, double radius, double height, const Vec3& direction,
             SurfaceProperties color)
        : Shape(color), radius(radius), height(height), center_base(base),
          direction(direction.norm()), center_top(base + direction.norm() * height), is_base(true),
          is_top(true) {
        // Object-space reference axis is +y. Build the rotation that takes
        // the cylinder's world axis 'direction' to +y.
        Vec3 target(0, 1, 0);
        Vec3 axis = this->direction.cross(target);
        double cos_angle = this->direction.dot(target);

        Mat4 rotation = Mat4::identity();

        if (cos_angle < -0.999999) {
            // direction ≈ -target: rotate π about any perpendicular axis
            Ray3D ray;
            ray.origin = Vec3(0, 0, 0);
            ray.direction = Vec3(1, 0, 0);
            rotation = Mat4::rotation_any(M_PI, ray);
        } else if (axis.mag() > 1e-8) {
            Ray3D ray;
            ray.origin = Vec3(0, 0, 0); // ← ensure origin is (0,0,0)
            ray.direction = axis.norm();
            double angle = std::acos(std::clamp(cos_angle, -1.0, 1.0));
            rotation = Mat4::rotation_any(angle, ray);
        }

        // world → object: first translate base to origin, then rotate direction → +y
        inv_matrix = rotation * Mat4::translation(-base.x, -base.y, -base.z);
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

        result->inv_matrix = matrix * this->inv_matrix;

        return result;
    }
};
} // namespace cg
