#pragma once
#include <cmath>

class Vec3 {
      public:
        double x;
        double y;
        double z;

        // Construtores
        Vec3() : x(0.0), y(0.0), z(0.0) {}
        Vec3(double x, double y, double z) : x(x), y(y), z(z) {}

        // Operadores Aritméticos
        Vec3 operator+(const Vec3 &b) const {
            return Vec3(x + b.x, y + b.y, z + b.z);
        }

        Vec3 operator-(const Vec3 &b) const {
            return Vec3(x - b.x, y - b.y, z - b.z);
        }

        Vec3 operator*(const double &n) const {
            return Vec3(x * n, y * n, z * n);
        }

        Vec3 operator/(const double &n) const {
            return Vec3(x / n, y / n, z / n);
        }

        Vec3 operator-() const {
            return Vec3(-x, -y, -z);
        }

        // Permite a multiplicação por escalar à esquerda: escalar * vetor (ex: 2.0 * v)
        friend Vec3 operator*(double n, const Vec3 &v) {
            return v * n;
        }

        // Operadores de Comparação
        bool operator==(const Vec3 &b) const {
            return (x == b.x) && (y == b.y) && (z == b.z);
        }

        bool operator!=(const Vec3 &b) const {
            return !(*this == b);
        }

        // Produto Escalar (Dot Product)
        double dot(const Vec3 &b) const {
            return x * b.x + y * b.y + z * b.z;
        }

        // Produto Vetorial (Cross Product)
        Vec3 cross(const Vec3 &b) const {
            return Vec3(
                y * b.z - z * b.y,
                z * b.x - x * b.z,
                x * b.y - y * b.x
            );
        }

        Vec3 cross_at(const Vec3 &b) const {
            return this->cross(b);
        }

        // Módulo (Comprimento do Vetor)
        double mag() const {
            return std::sqrt(x * x + y * y + z * z);
        }

        // Vetor Normalizado (Vetor Unitário)
        Vec3 norm() const {
            double m = mag();
            if (m == 0.0) return Vec3(0.0, 0.0, 0.0);
            return *this / m;
        }

        // Alias para compatibilidade com o pipeline da Câmera
        Vec3 normalized() const {
            return norm();
        }

        // Projeção Ortogonal de 'this' sobre 'b'
        Vec3 projection(const Vec3 &b) const {
            double b_mag_sq = b.x * b.x + b.y * b.y + b.z * b.z;
            if (b_mag_sq == 0.0) return Vec3(0.0, 0.0, 0.0);
            return b * (this->dot(b) / b_mag_sq);
        }

        // Projeção quando o vetor 'b' já está normalizado
        Vec3 projection_normalized(const Vec3 &b) const {
            return b * this->dot(b);
        }
};
