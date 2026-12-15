#pragma once

#include "general_utils/vec3.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace cg {
class Texture {
  public:
    int width = 0;
    int height = 0;
    std::vector<Vec3> pixels; // linha por linha, de cima para baixo, RGB em [0, 1]

    bool valid() const {
        return width > 0 && height > 0 &&
               pixels.size() == static_cast<std::size_t>(width) * height;
    }

    // u e v em [0, 1]; valores fora disso se repetem. v = 1 é o topo da imagem.
    Vec3 sample(double u, double v) const {
        u -= std::floor(u);
        v -= std::floor(v);

        int x = std::min(static_cast<int>(u * width), width - 1);
        int y = std::min(static_cast<int>((1.0 - v) * height), height - 1);

        return pixels[static_cast<std::size_t>(y) * width + x];
    }
};
} // namespace cg
