#pragma once

#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "Pixel.hpp"

// =========================================================
// EFEITOS VISUAIS ("sensacao de jogo"), todos 2D e em pixel:
// particulas, numeros flutuantes, carta voando ate o alvo,
// tremor de tela e clarao vermelho.
// =========================================================

struct Particula {
    Vector2 pos;
    Vector2 vel;
    Color cor;
    float vida;
    float vidaMaxima;
    int tamanho;
    float gravidade;
};

struct TextoFlutuante {
    std::string texto;
    Vector2 pos;
    Color cor;
    float vida;
};

struct CartaVoando {
    std::vector<std::string> icone;  // copia da arte (a carta original ja foi pro descarte)
    Color cor;
    Rectangle origem;
    Vector2 destino;
    float progresso;  // 0 -> 1
};

class Efeitos {
private:
    std::vector<Particula> particulas;
    std::vector<TextoFlutuante> textos;
    std::vector<CartaVoando> cartas;
    float tremor = 0;  // intensidade em pixels
    float clarao = 0;   // opacidade do clarao vermelho

    static float aleatorio(float min, float max) {
        return min + (max - min) * (GetRandomValue(0, 10000) / 10000.0f);
    }

public:
    void explosao(Vector2 centro, Color cor, int quantidade, float forca = 280) {
        for (int i = 0; i < quantidade; i++) {
            float angulo = aleatorio(0, 6.283f);
            float velocidade = aleatorio(forca * 0.3f, forca);
            particulas.push_back({centro,
                                  {std::cos(angulo) * velocidade, std::sin(angulo) * velocidade - 120},
                                  i % 3 == 0 ? WHITE : cor, 0.9f, 0.9f, GetRandomValue(1, 2) * 4, 520});
        }
    }

    void brilhoSubindo(Rectangle area, Color cor, int quantidade) {
        for (int i = 0; i < quantidade; i++) {
            particulas.push_back({{aleatorio(area.x, area.x + area.width), aleatorio(area.y, area.y + area.height)},
                                  {0, -aleatorio(40, 120)}, cor, 1.0f, 1.0f, 4, 0});
        }
    }

    void confete(int quantidade) {
        const Color cores[] = {RED, ORANGE, Pixel::AMARELO, GREEN, Pixel::AZUL, Pixel::ROXO, WHITE};
        for (int i = 0; i < quantidade; i++) {
            particulas.push_back({{aleatorio(0, (float)GetScreenWidth()), aleatorio(-60, -10)},
                                  {aleatorio(-60, 60), aleatorio(80, 200)},
                                  cores[GetRandomValue(0, 6)], 4.0f, 4.0f, GetRandomValue(1, 2) * 4, 40});
        }
    }

    void texto(const std::string& t, Vector2 pos, Color cor) { textos.push_back({t, pos, cor, 1.3f}); }

    void cartaVoando(const std::vector<std::string>& icone, Color cor, Rectangle origem, Vector2 destino) {
        cartas.push_back({icone, cor, origem, destino, 0});
    }

    void tremer(float intensidade) { tremor = std::max(tremor, intensidade); }
    void piscarVermelho(float intensidade) { clarao = std::max(clarao, intensidade); }

    void limpar() {
        particulas.clear();
        textos.clear();
        cartas.clear();
        tremor = clarao = 0;
    }

    void atualizar(float dt) {
        for (auto& p : particulas) {
            p.vel.y += p.gravidade * dt;
            p.pos.x += p.vel.x * dt;
            p.pos.y += p.vel.y * dt;
            p.vida -= dt;
        }
        particulas.erase(std::remove_if(particulas.begin(), particulas.end(),
                                        [](const Particula& p) { return p.vida <= 0; }),
                         particulas.end());

        for (auto& t : textos) {
            t.pos.y -= 40 * dt;
            t.vida -= dt;
        }
        textos.erase(std::remove_if(textos.begin(), textos.end(),
                                    [](const TextoFlutuante& t) { return t.vida <= 0; }),
                     textos.end());

        for (auto& c : cartas) c.progresso += dt / 0.35f;
        cartas.erase(std::remove_if(cartas.begin(), cartas.end(),
                                    [](const CartaVoando& c) { return c.progresso >= 1; }),
                     cartas.end());

        tremor = std::max(0.0f, tremor - 40 * dt);
        clarao = std::max(0.0f, clarao - dt);
    }

    // Deslocamento aleatorio da "camera" enquanto a tela treme
    Vector2 deslocamentoTremor() const {
        if (tremor < 1) return {0, 0};
        int t = (int)tremor;
        return {(float)GetRandomValue(-t, t), (float)GetRandomValue(-t, t)};
    }

    void desenhar() const {
        // Cartas voando: encolhem enquanto vao ate o alvo
        for (const auto& c : cartas) {
            float e = 1 - (1 - c.progresso) * (1 - c.progresso);  // desacelera no fim
            float escala = 1 - 0.75f * e;
            Vector2 inicio = {c.origem.x + c.origem.width / 2, c.origem.y + c.origem.height / 2};
            Vector2 pos = {inicio.x + (c.destino.x - inicio.x) * e, inicio.y + (c.destino.y - inicio.y) * e};
            float w = c.origem.width * escala, h = c.origem.height * escala;
            Pixel::desenharPainel({pos.x - w / 2, pos.y - h / 2, w, h}, Pixel::PAINEL, c.cor,
                                  std::max(2, (int)(5 * escala)));
            int px = std::max(1, (int)(8 * escala));
            Pixel::desenharFigura(c.icone, (int)(pos.x - c.icone[0].size() * px / 2.0f),
                                  (int)(pos.y - c.icone.size() * px / 2.0f), px);
        }

        for (const auto& p : particulas) {
            float alfa = std::min(1.0f, p.vida / p.vidaMaxima * 1.5f);
            DrawRectangle((int)p.pos.x, (int)p.pos.y, p.tamanho, p.tamanho, Fade(p.cor, alfa));
        }

        for (const auto& t : textos) {
            float alfa = std::min(1.0f, t.vida * 2);
            DrawText(t.texto.c_str(), (int)t.pos.x + 2, (int)t.pos.y + 2, 20, Fade(BLACK, alfa));
            DrawText(t.texto.c_str(), (int)t.pos.x, (int)t.pos.y, 20, Fade(t.cor, alfa));
        }
    }

    void desenharClarao() const {
        if (clarao > 0) DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, clarao));
    }
};
