
#pragma once

#include <raylib.h>

#include <cmath>
#include <stdexcept>
#include <string>

namespace cg {

class Texture {
  private:
    Image image;

  public:
    Texture(const std::string& path) {
        image = LoadImage(path.c_str());

        if (image.data == nullptr)
            throw std::runtime_error("Failed to load texture: " + path);

        ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    }

    ~Texture() {
        if (image.data != nullptr)
            UnloadImage(image);
    }

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Color sample(double u, double v) const {
        // Repetição da textura.
        u -= std::floor(u);
        v -= std::floor(v);

        // Conversão de UV para coordenadas da imagem.
        int x = static_cast<int>(u * image.width);
        int y = static_cast<int>(v * image.height);

        // Inverte V para usar origem inferior esquerda.
        y = image.height - 1 - y;

        return GetImageColor(image, x, y);
    }
};

} // namespace cg
