#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <thread>
#include <vector>

#include "general_utils/mat4.hpp"
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "scene_utils/surface_properties.hpp"
#include "scene_utils/world.hpp"

namespace cg {
enum class ProjectionType { PERSPECTIVE, ORTHOGRAPHIC, OBLIQUE };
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
    double xmin = -100.0;
    double xmax = 100.0;
    double ymin = -75.0;
    double ymax = 75.0;

    // Distância focal
    double d = 100.0;

    // Projeção
    ProjectionType projection = ProjectionType::PERSPECTIVE;
    double oblique_angle = M_PI / 4.0;
    double oblique_factor = 1.0;

    Eye() : eye(0, 0, 0), at(0, 0, -1), up(0, 1, 0) {}

    Eye(Vec3 eye, Vec3 at, Vec3 up) : eye(eye), at(at), up(up) {}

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

    void setWindow(double xmin, double xmax, double ymin, double ymax) {
        if (xmin >= xmax || ymin >= ymax)
            throw std::invalid_argument("Invalid camera window");

        this->xmin = xmin;
        this->xmax = xmax;
        this->ymin = ymin;
        this->ymax = ymax;
    }

    void setFocalDistance(double d) {
        if (d <= 0)
            throw std::invalid_argument("Invalid focal distance");

        this->d = d;
    }

    void setProjection(ProjectionType type) {
        projection = type;
    }

    void setOblique(double angle, double factor) {
        oblique_angle = angle;
        oblique_factor = factor;
    }

    double windowWidth() const {
        return xmax - xmin;
    }

    double windowHeight() const {
        return ymax - ymin;
    }

    // Coordenadas de mundo -> coordenadas de câmera
    Mat4 fromWorldMatrix() const {
        Vec3 k = (eye - at).norm();
        Vec3 i = up.cross(k).norm();
        Vec3 j = k.cross(i);

        return Mat4::from({i.x, i.y, i.z, -i.dot(eye), j.x, j.y, j.z, -j.dot(eye), k.x, k.y, k.z,
                           -k.dot(eye), 0, 0, 0, 1});
    }

    // Gera o raio de um pixel em coordenadas de câmera
    Ray3D generateRay(int i, int j) const {
        double dx = (xmax - xmin) / width_res;
        double dy = (ymax - ymin) / height_res;

        double x = xmin + dx * (j + 0.5);
        double y = ymax - dy * (i + 0.5);

        switch (projection) {
        case ProjectionType::PERSPECTIVE:
            return generatePerspectiveRay(x, y);

        case ProjectionType::ORTHOGRAPHIC:
            return generateOrthographicRay(x, y);

        case ProjectionType::OBLIQUE:
            return generateObliqueRay(x, y);
        }

        throw std::invalid_argument("Invalid projection type");
    }

    std::shared_ptr<Shape> pick(int i, int j, const World& world) const {
        Mat4 view = fromWorldMatrix();
        World camera_world = transformWorld(world, view);

        Ray3D ray = generateRay(i, j);

        double closest_so_far = std::numeric_limits<double>::infinity();
        int closest_index = -1;

        const auto& objects = camera_world.getObjects();

        for (int index = 0; index < objects.size(); ++index) {
            Interseption intersection;

            if (objects[index]->intercepts(ray, intersection) && intersection.t > 0.0 &&
                intersection.t < closest_so_far) {

                closest_so_far = intersection.t;
                closest_index = index;
            }
        }

        if (closest_index == -1)
            return nullptr;

        return world.getObjects()[closest_index];
    }

    // Gera o frame completo da cena
    std::vector<std::vector<SurfaceProperties>> renderFrame(const World& world) const {
        if (width_res <= 0 || height_res <= 0 || windowWidth() <= 0.0 || windowHeight() <= 0.0 ||
            d <= 0.0) {
            throw std::invalid_argument("Invalid camera parameters");
        }

        Vec3 k = eye - at;

        if (k.mag() < 1e-12 || up.mag() < 1e-12 || up.cross(k).mag() < 1e-12) {
            throw std::invalid_argument("Invalid camera orientation");
        }

        Mat4 view = fromWorldMatrix();
        World camera_world = transformWorld(world, view);

        std::vector<std::vector<SurfaceProperties>> frame(
            height_res, std::vector<SurfaceProperties>(width_res));

        unsigned int num_threads = std::thread::hardware_concurrency();

        if (num_threads == 0)
            num_threads = 8;

        num_threads = std::min(num_threads, static_cast<unsigned int>(height_res));

        std::vector<std::thread> threads;

        int rows_per_thread = height_res / num_threads;
        int remaining_rows = height_res % num_threads;

        int start = 0;

        for (unsigned int t = 0; t < num_threads; ++t) {
            int rows = rows_per_thread + (t < remaining_rows ? 1 : 0);
            int end = start + rows;

            threads.emplace_back([this, &frame, &camera_world, start, end]() {
                for (int i = start; i < end; ++i) {
                    for (int j = 0; j < width_res; ++j) {
                        Ray3D ray = generateRay(i, j);
                        frame[i][j] = traceRay(ray, camera_world);
                    }
                }
            });

            start = end;
        }

        for (auto& thread : threads) {
            thread.join();
        }

        return frame;
    }

  private:
    // Calcula a iluminação Phong
    Vec3 pixelColor(const World& world, const std::shared_ptr<Shape>& shape, const Vec3& dir,
                    const Interseption& intersection) const {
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
                    if (shadow_intersection.t > 1e-8 && shadow_intersection.t < 1.0) {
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

                Vec3 e_dif = light->intensity.cross_at(shape->color.k_dif) * nl;

                Vec3 e_esp = (rv > 0.0) ? light->intensity.cross_at(shape->color.k_esp) *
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

            if (object->intercepts(ray, intersection) && intersection.t > 0.0 &&
                intersection.t < closest_so_far) {

                closest_so_far = intersection.t;
                closest_intersection = intersection;
                hit_object = object;
            }
        }

        Vec3 color{0, 0, 0};

        if (hit_object) {
            color = pixelColor(world, hit_object, ray.direction, closest_intersection);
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

            transformed_light->position = matrix.transform(light->position, 1.0);

            result.addLight(transformed_light);
        }

        return result;
    }
    // Gera raio para projeção perspectiva
    Ray3D generatePerspectiveRay(double x, double y) const {
        return Ray3D(Vec3{0, 0, 0}, Vec3{x, y, -d}.norm());
    }

    // Gera raio para projeção ortográfica
    Ray3D generateOrthographicRay(double x, double y) const {
        return Ray3D(Vec3{x, y, -d}, Vec3{0, 0, -1});
    }

    // Gera raio para projeção oblíqua
    Ray3D generateObliqueRay(double x, double y) const {
        Vec3 direction{oblique_factor * std::cos(oblique_angle),
                       oblique_factor * std::sin(oblique_angle), -1};

        return Ray3D(Vec3{x, y, -d}, direction.norm());
    }
};
} // namespace cg
