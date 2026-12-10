#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <vector>

#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/ray.hpp"
#include "scene_utils/world.hpp"

namespace cg {
class Eye {
  public:
    // Posição e orientação
    Vec3 eye;
    Vec3 at;
    Vec3 up;

    // Resolução
    int width_res = 800;
    int height_res = 600;

    // Janela de projeção
    double w_width = 2.0;
    double w_height = 1.5;

    // Distância focal
    double d = 1.0;

    Eye() : eye(0, 0, 0), at(0, 0, -1), up(0, 1, 0) {}

    Eye(Vec3 eye, Vec3 at, Vec3 up)
        : eye(eye), at(at), up(up) {}

    // Setters
    void setEye(const Vec3& p) {
        eye = p;
    }

    void setAt(const Vec3& a) {
        at = a;
    }

    void setUp(const Vec3& u) {
        up = u;
    }

    void setResolution(int w, int h) {
        if (w <= 0 || h <= 0)
            throw std::invalid_argument("Invalid camera resolution");

        width_res = w;
        height_res = h;
    }

    void setWindowSize(double w, double h) {
        if (w <= 0.0 || h <= 0.0)
            throw std::invalid_argument("Invalid camera window size");

        w_width = w;
        w_height = h;
    }

    void setFocalDistance(double dist) {
        if (dist <= 0.0)
            throw std::invalid_argument("Invalid focal distance");

        d = dist;
    }

    // Coordenadas de mundo -> coordenadas de câmera
    Mat4 fromWorldMatrix() const {
        Vec3 k = (eye - at).norm();
        Vec3 i = up.cross(k).norm();
        Vec3 j = k.cross(i);

        return Mat4::from({
            i.x, i.y, i.z, -i.dot(eye),
            j.x, j.y, j.z, -j.dot(eye),
            k.x, k.y, k.z, -k.dot(eye),
            0,   0,   0,    1
        });
    }

    // Gera o raio de um pixel em coordenadas de câmera
    Ray3D generateRay(int i, int j) const {
        double dx = w_width / width_res;
        double dy = w_height / height_res;

        double x = -w_width / 2.0 + dx * (j + 0.5);
        double y = w_height / 2.0 - dy * (i + 0.5);

        return Ray3D(
            Vec3(0, 0, 0),
            Vec3(x, y, -d).norm()
        );
    }

    // Gera o frame completo da cena
    std::vector<std::vector<SurfaceProperties>> renderFrame(const World& world) const {
        if (width_res <= 0 || height_res <= 0 ||
            w_width <= 0.0 || w_height <= 0.0 || d <= 0.0) {
            throw std::invalid_argument("Invalid camera parameters");
        }

        Vec3 k = eye - at;

        if (k.mag() < 1e-12 ||
            up.mag() < 1e-12 ||
            up.cross(k).mag() < 1e-12) {
            throw std::invalid_argument("Invalid camera orientation");
        }

        Mat4 view = fromWorldMatrix();
        World camera_world = transformWorld(world, view);

        std::vector<std::vector<SurfaceProperties>> frame(
            height_res,
            std::vector<SurfaceProperties>(width_res)
        );

        for (int i = 0; i < height_res; ++i) {
            for (int j = 0; j < width_res; ++j) {
                Ray3D ray = generateRay(i, j);
                frame[i][j] = traceRay(ray, camera_world);
            }
        }

        return frame;
    }

  private:
    // Calcula a iluminação Phong
    Vec3 pixelColor(
        const World& world,
        const std::shared_ptr<Shape>& shape,
        const Vec3& dir,
        const Interseption& intersection
    ) const {
        Vec3 e_ret = world.getAmbientLight().cross_at(shape->color.k_amb);

        Vec3 n = intersection.normal.norm();
        Vec3 v = (-1.0 * dir).norm();

        for (const std::shared_ptr<Light>& light : world.getLights()) {
            Vec3 l = light->position - intersection.point;

            if (l.mag() < 1e-12)
                continue;

            // Verifica se existe sombra
            Ray3D light_ray(intersection.point, l);

            bool isShadow = false;

            for (const std::shared_ptr<Shape>& object : world.getObjects()) {
                if (object == shape)
                    continue;

                Interseption shadow_intersection;

                if (object->intercepts(light_ray, shadow_intersection)) {
                    if (shadow_intersection.t > 1e-8 &&
                        shadow_intersection.t < 1.0) {
                        isShadow = true;
                        break;
                    }
                }
            }

            if (isShadow)
                continue;

            l = l.norm();

            double nl = n.dot(l);

            // Iluminação difusa e especular
            if (nl > 0.0) {
                Vec3 r = n * (2.0 * nl) - l;
                double rv = r.dot(v);

                Vec3 e_dif =
                    light->intensity.cross_at(shape->color.k_dif) * nl;

                Vec3 e_esp = (rv > 0.0)
                    ? light->intensity.cross_at(shape->color.k_esp) *
                          std::pow(rv, shape->color.alpha)
                    : Vec3{0, 0, 0};

                e_ret = e_ret + e_dif + e_esp;
            }
        }

        e_ret.x = std::clamp(e_ret.x, 0.0, 1.0);
        e_ret.y = std::clamp(e_ret.y, 0.0, 1.0);
        e_ret.z = std::clamp(e_ret.z, 0.0, 1.0);

        return e_ret;
    }

    // Calcula a cor de um raio
    SurfaceProperties traceRay(Ray3D ray, const World& world) const {
        double closest_so_far = std::numeric_limits<double>::infinity();

        std::shared_ptr<Shape> hit_object = nullptr;
        Interseption closest_intersection;

        for (const std::shared_ptr<Shape>& object : world.getObjects()) {
            Interseption intersection;

            if (object->intercepts(ray, intersection) &&
                intersection.t > 0.0 &&
                intersection.t < closest_so_far) {

                closest_so_far = intersection.t;
                closest_intersection = intersection;
                hit_object = object;
            }
        }

        Vec3 color{0, 0, 0};

        if (hit_object) {
            color = pixelColor(
                world,
                hit_object,
                ray.direction,
                closest_intersection
            );
        }

        SurfaceProperties result;
        result.k_dif = color;

        return result;
    }

    // Transforma o mundo para coordenadas de câmera
    World transformWorld(const World& world, const Mat4& matrix) const {
        World result;

        result.setAmbientLight(world.getAmbientLight());

        // Transforma os objetos
        for (const auto& object : world.getObjects()) {
            result.addObject(object->transformed(matrix));
        }

        // Transforma as luzes
        for (const auto& light : world.getLights()) {
            auto transformed_light = std::make_shared<Light>(*light);

            transformed_light->position =
                matrix.transform(light->position, 1.0);

            result.addLight(transformed_light);
        }

        return result;
    }
};
}
