#pragma once
#include <vector>
#include <cmath>
#include "general_utils/vec3.hpp"
#include "scene_utils/ray.hpp"
#include "scene_utils/color.hpp"
#include "scene_utils/world.hpp"

class Camera {
  public:
    // Posição e Orientação
    Vec3 point; // Posição do olho/câmera no mundo (Eye)
    Vec3 at;    // Ponto para onde olha (Target)
    Vec3 up;    // Vetor indicando "para cima"

    // Parâmetros da Janela de Projeção (View Window & Screen)
    int width_res = 800;    // Resolução horizontal em pixels
    int height_res = 600;   // Resolução vertical em pixels
    double w_width = 2.0;   // Largura da janela no mundo
    double w_height = 1.5;  // Altura da janela no mundo
    double d = 1.0;         // Distância focal (da câmera até a janela)

    // Construtores
    Camera() : point(Vec3(0, 0, 0)), at(Vec3(0, 0, -1)), up(Vec3(0, 1, 0)) {}
    Camera(Vec3 point, Vec3 at, Vec3 up) : point(point), at(at), up(up) {}

    // Setters
    void setPoint(const Vec3 &p) { point = p; }
    void setAt(const Vec3 &a) { at = a; }
    void setUp(const Vec3 &u) { up = u; }
    void setResolution(int w, int h) { width_res = w; height_res = h; }
    void setWindowSize(double w, double h) { w_width = w; w_height = h; }
    void setFocalDistance(double dist) { d = dist; }

    // Calcula os raios primários para um pixel (i, j)
    Ray generateRay(int i, int j, const Vec3 &u, const Vec3 &v, const Vec3 &w) const {
        // Tamanho de cada pixel no espaço do mundo
        double dx = w_width / width_res;
        double dy = w_height / height_res;

        // Coordenadas do centro do pixel relativas à janela de projeção
        double x_c = -w_width / 2.0 + dx * (j + 0.5);
        double y_c =  w_height / 2.0 - dy * (i + 0.5);

        // Ponto na janela em coordenadas de mundo
        Vec3 p_window = point + (u * x_c) + (v * y_c) - (w * d);

        // O raio parte da posição da câmera em direção ao ponto na janela
        Vec3 direction = (p_window - point).norm();
        return Ray(point, direction);
    }

    // Gera a matriz/matriz de cores correspondente ao frame completo da cena
    std::vector<std::vector<Color>> renderFrame(const World &world) {
        // 1. Calcula a Base Ortonormal da Câmera (u, v, w)
        Vec3 w_vec = (point - at).norm();
        Vec3 u_vec = up.cross(w_vec).norm();
        Vec3 v_vec = w_vec.cross(u_vec);

        // 2. Prepara a estrutura do Frame (largura x altura)
        std::vector<std::vector<Color>> frame(height_res, std::vector<Color>(width_res));

        // 3. Loop sobre todos os pixels da tela (linha i, coluna j)
        for (int i = 0; i < height_res; ++i) {
            for (int j = 0; j < width_res; ++j) {
                // Lança o raio primário
                Ray ray = generateRay(i, j, u_vec, v_vec, w_vec);

                // Determina a cor do pixel através do cálculo de interseção/iluminação no Mundo
                frame[i][j] = traceRay(ray, world);
            }
        }

        return frame;
    }

  private:
    // Função auxiliar de sombreamento/iluminação simples (Ray Tracing)
    Color traceRay(Ray &ray, const World &world) {
        Interseption closest_interseption;
        closest_interseption.t = -1.0;
        std::shared_ptr<Shape> hit_object = nullptr;

        // Busca a primeira interseção no mundo
        for (const auto &obj : world.getObjects()) {
            Interseption inter;
            if (obj->intercepts(ray, inter)) {
                if (closest_interseption.t < 0 || inter.t < closest_interseption.t) {
                    closest_interseption = inter;
                    hit_object = obj;
                }
            }
        }

        // Se atingiu algum objeto, retorna a cor (expansível para modelo de Iluminação Phong)
        if (hit_object) {
            return hit_object->color;
        }

        // Cor de fundo (Background / Skybox)
        Color background;
        background.k_dif = Vec3(0.0, 0.0, 0.0); // Preto por padrão
        return background;
    }
};
