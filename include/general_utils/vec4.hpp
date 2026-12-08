#pragma once
#include <cmath>
#include <stdexcept>
#include "general_utils/vec3.hpp"

class Vec4 {
      public:
        double x, y, z, w;

        // Construtores
        Vec4() : x(0.0), y(0.0), z(0.0), w(0.0) {}
        Vec4(double x, double y, double z, double w) : x(x), y(y), z(z), w(w) {}
        Vec4(const Vec3 &coords, double w) : x(coords.x), y(coords.y), z(coords.z), w(w) {}

        // Operadores Aritméticos
        Vec4 operator+(const Vec4 &b) const {
            return Vec4(x + b.x, y + b.y, z + b.z, w + b.w);
        }

        Vec4 operator-(const Vec4 &b) const {
            return Vec4(x - b.x, y - b.y, z - b.z, w - b.w);
        }

        Vec4 operator*(const double &n) const {
            return Vec4(x * n, y * n, z * n, w * n);
        }

        Vec4 operator-() const {
            return Vec4(-x, -y, -z, -w);
        }

        // Permite a multiplicação por escalar à esquerda: escalar * vetor (ex: 2.0 * v)
        friend Vec4 operator*(double n, const Vec4 &v) {
            return v * n;
        }

        // Produto Escalar (Dot Product)
        double dot(const Vec4 &b) const {
            return x * b.x + y * b.y + z * b.z + w * b.w;
        }

        // Conversões para Coordenadas Tridimensionais (Vec3)
        Vec3 to_point3() const {
            if (std::abs(w) < 1e-12) {
                throw std::runtime_error(
                    "Não é possível converter Vec4 para ponto: w é zero");
            }
            return Vec3(x / w, y / w, z / w);
        }

        Vec3 to_direction3() const {
            return Vec3(x, y, z);
        }
};
