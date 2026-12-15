#pragma once

#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <numeric>

namespace cg {
class Mat4 {
  public:
    std::array<double, 16> m;

    // Construtor: matriz identidade
    Mat4() : m{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1} {}

    // Montar matriz a partir de um array
    static Mat4 from(std::array<double, 16> values) {
        Mat4 result;
        result.m = values;
        return result;
    }

    // Acesso aos elementos
    double& operator()(int i, int j) {
        return m[i * 4 + j];
    }

    const double& operator()(int i, int j) const {
        return m[i * 4 + j];
    }

    // Matriz identidade
    static Mat4 identity() {
        return Mat4();
    }

    // Matriz nula
    static Mat4 zero() {
        Mat4 result;
        result.m.fill(0.0);
        return result;
    }

    // Multiplicação de matrizes
    Mat4 operator*(const Mat4& other) const {
        Mat4 result = Mat4::zero();

        int index = 0;

        std::generate(result.m.begin(), result.m.end(), [&]() {
            int i = index / 4;
            int j = index++ % 4;

            std::array<double, 4> column = {other(0, j), other(1, j), other(2, j), other(3, j)};

            return std::inner_product(m.begin() + i * 4, m.begin() + i * 4 + 4, column.begin(),
                                      0.0);
        });

        return result;
    }

    Vec3 transform(const Vec3& v, double w) const {
        std::array<double, 4> result = {
            (*this)(0, 0) * v.x + (*this)(0, 1) * v.y + (*this)(0, 2) * v.z + (*this)(0, 3) * w,
            (*this)(1, 0) * v.x + (*this)(1, 1) * v.y + (*this)(1, 2) * v.z + (*this)(1, 3) * w,
            (*this)(2, 0) * v.x + (*this)(2, 1) * v.y + (*this)(2, 2) * v.z + (*this)(2, 3) * w,
            (*this)(3, 0) * v.x + (*this)(3, 1) * v.y + (*this)(3, 2) * v.z + (*this)(3, 3) * w};

        if (result[3] == 0) {
            return Vec3{result[0], result[1], result[2]};
        };

        return Vec3{result[0] / result[3], result[1] / result[3], result[2] / result[3]};
    }

    Mat4 transpose() const {
        Mat4 result;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                result(i, j) = (*this)(j, i);
            }
        }

        return result;
    }

    static cg::Mat4 invert_linear3x3(const cg::Mat4& M) {
        double a = M(0, 0), b = M(0, 1), c = M(0, 2);
        double d = M(1, 0), e = M(1, 1), f = M(1, 2);
        double g = M(2, 0), h = M(2, 1), i = M(2, 2);

        double A = (e * i - f * h), B = -(d * i - f * g), C = (d * h - e * g);
        double D = -(b * i - c * h), E = (a * i - c * g), F = -(a * h - b * g);
        double G = (b * f - c * e), H = -(a * f - c * d), I = (a * e - b * d);

        double det = a * A + b * B + c * C;
        double inv = 1.0 / det;

        return cg::Mat4::from({A * inv, D * inv, G * inv, 0, B * inv, E * inv, H * inv, 0, C * inv,
                               F * inv, I * inv, 0, 0, 0, 0, 1});
    }

    static Mat4 translation(double x, double y, double z) {
        return Mat4::from({1, 0, 0, x, 0, 1, 0, y, 0, 0, 1, z, 0, 0, 0, 1});
    }

    static Mat4 scale(double x, double y, double z) {
        return Mat4::from({x, 0, 0, 0, 0, y, 0, 0, 0, 0, z, 0, 0, 0, 0, 1});
    }

    static Mat4 rotationX(double angle) {
        double c = std::cos(angle);
        double s = std::sin(angle);

        return Mat4::from({1, 0, 0, 0, 0, c, -s, 0, 0, s, c, 0, 0, 0, 0, 1});
    }

    static Mat4 rotationY(double angle) {
        double c = std::cos(angle);
        double s = std::sin(angle);

        return Mat4::from({c, 0, s, 0, 0, 1, 0, 0, -s, 0, c, 0, 0, 0, 0, 1});
    }

    static Mat4 rotationZ(double angle) {
        double c = std::cos(angle);
        double s = std::sin(angle);

        return Mat4::from({c, -s, 0, 0, s, c, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1});
    }

    static Mat4 rotation_any(double angle, const Ray3D& ray) {
        // Guard: zero-length direction → no rotation
        double len = ray.direction.mag();
        if (len < 1e-12)
            return Mat4::identity();

        Vec3 axis = ray.direction / len; // unit axis (no division by zero)

        double cosa = std::cos(angle);
        double sina = std::sin(angle);

        double x = axis.x;
        double y = axis.y;
        double z = axis.z;

        double m12 = x * y * (1 - cosa) - z * sina;
        double m13 = x * z * (1 - cosa) + y * sina;
        double m21 = x * y * (1 - cosa) + z * sina;
        double m23 = y * z * (1 - cosa) - x * sina;
        double m31 = x * z * (1 - cosa) - y * sina;
        double m32 = y * z * (1 - cosa) + x * sina;

        // Rodrigues rotation about the axis through the ORIGIN
        Mat4 R = Mat4::from({x * x * (1 - cosa) + cosa, m12, m13, 0, m21, y * y * (1 - cosa) + cosa,
                             m23, 0, m31, m32, z * z * (1 - cosa) + cosa, 0, 0, 0, 0, 1});

        // Rotation about the line through ray.origin with direction 'axis':
        //   p' = T(origin) · R · T(−origin) · p
        const Vec3& p = ray.origin;
        if (p.mag() < 1e-12)
            return R; // axis passes through the origin → no wrap needed

        return Mat4::translation(p.x, p.y, p.z) * R * Mat4::translation(-p.x, -p.y, -p.z);
    }

    static Mat4 shearing(double sh_xy, double sh_xz, double sh_yx, double sh_yz, double sh_zx,
                         double sh_zy) {
        return Mat4::from({1, sh_xy, sh_xz, 0, sh_yx, 1, sh_yz, 0, sh_zx, sh_zy, 1, 0, 0, 0, 0, 1});
    }

    static Mat4 reflection_XYZ(bool x, bool y, bool z) {
        return Mat4::from({x ? -1.0 : 1.0, 0, 0, 0, 0, y ? -1.0 : 1.0, 0, 0, 0, 0, z ? -1.0 : 1.0,
                           0, 0, 0, 0, 1});
    }

    static Mat4 reflection_any(Vec3 normal, Vec3 point) {
        double s12 = -2.0 * normal.x * normal.y;
        double s21 = s12;
        double s13 = -2.0 * normal.x * normal.z;
        double s31 = s13;
        double s23 = -2.0 * normal.y * normal.z;
        double s32 = s23;
        double s11 = 1.0 - 2.0 * normal.x * normal.x;
        double s22 = 1.0 - 2.0 * normal.y * normal.y;
        double s33 = 1.0 - 2.0 * normal.z * normal.z;
        Mat4 s = Mat4::from({s11, s12, s13, 0, s21, s22, s23, 0, s31, s32, s33, 0, 0, 0, 0, 1});
        if (point.dot(normal) == 0)
            return s;
        return translation(point.x, point.y, point.z) * s *
               translation(-point.x, -point.y, -point.z);
    }
};
} // namespace cg
