// =========================================================
// Efeitos.cpp: as animacoes do jogo (particulas, textos que sobem,
// carta voando, tremor de tela e clarao vermelho).
// =========================================================
#include "Efeitos.h"

// Numero aleatorio com casas decimais entre min e max (a Raylib so sorteia inteiros).
float Efeitos::aleatorio(float min, float max) {
    return min + (max - min) * (GetRandomValue(0, 10000) / 10000.0f);
}

// Explosao: cria varias particulas no centro, cada uma com direcao e velocidade
// aleatorias. Depois a gravidade puxa elas para baixo.
void Efeitos::explosao(Vector2 centro, Color cor, int quantidade, float forca) {
    for (int i = 0; i < quantidade; i++) {
        // Direcao aleatoria (0 a 360 graus, em radianos) e velocidade aleatoria
        float angulo = aleatorio(0, 6.283f);
        float velocidade = aleatorio(forca * 0.3f, forca);
        // cos e sin transformam o angulo em velocidade x e y; o -120 joga um pouco para cima
        particulas.push_back({centro,
                              {std::cos(angulo) * velocidade, std::sin(angulo) * velocidade - 120},
                              i % 3 == 0 ? WHITE : cor, 0.9f, 0.9f, GetRandomValue(1, 2) * 4, 520});
    }
}

// Brilho subindo (cura e escudo): particulas sem gravidade que sobem devagar.
void Efeitos::brilhoSubindo(Rectangle area, Color cor, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        particulas.push_back({{aleatorio(area.x, area.x + area.width), aleatorio(area.y, area.y + area.height)},
                              {0, -aleatorio(40, 120)}, cor, 1.0f, 1.0f, 4, 0});
    }
}

// Confete da vitoria: particulas coloridas caindo do topo da tela.
void Efeitos::confete(int quantidade) {
    const Color cores[] = {RED, ORANGE, Pixel::AMARELO, GREEN, Pixel::AZUL, Pixel::ROXO, WHITE};
    for (int i = 0; i < quantidade; i++) {
        particulas.push_back({{aleatorio(0, (float)GetScreenWidth()), aleatorio(-60, -10)},
                              {aleatorio(-60, 60), aleatorio(80, 200)},
                              cores[GetRandomValue(0, 6)], 4.0f, 4.0f, GetRandomValue(1, 2) * 4, 40});
    }
}

// Texto flutuante (ex.: "-400") que sobe e some em 1,3 segundo.
void Efeitos::texto(const std::string& t, Vector2 pos, Color cor) { textos.push_back({t, pos, cor, 1.3f}); }

// Animacao da carta jogada voando ate o alvo (chefe ou aluno).
void Efeitos::cartaVoando(const std::vector<std::string>& icone, Color cor, Rectangle origem, Vector2 destino) {
    cartas.push_back({icone, cor, origem, destino, 0});
}

// Faz a tela tremer (numero maior = tremor mais forte).
void Efeitos::tremer(float intensidade) { tremor = std::max(tremor, intensidade); }

// Pisca a tela de vermelho (quando o aluno leva dano).
void Efeitos::piscarVermelho(float intensidade) { clarao = std::max(clarao, intensidade); }

// Apaga todos os efeitos (ao voltar para o menu ou comecar outra partida).
void Efeitos::limpar() {
    particulas.clear();
    textos.clear();
    cartas.clear();
    tremor = clarao = 0;
}

// Roda 1 vez por quadro: move tudo e diminui o tempo de vida de cada efeito.
// dt = tempo desde o ultimo quadro; assim a animacao tem a mesma
// velocidade em qualquer computador.
void Efeitos::atualizar(float dt) {
    for (auto& p : particulas) {
        // Fisica simples: a gravidade muda a velocidade e a velocidade muda a posicao
        p.vel.y += p.gravidade * dt;
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.vida -= dt;
    }
    // std::erase_if (C++20): apaga da lista os efeitos que ja acabaram
    std::erase_if(particulas, [](const Particula& p) { return p.vida <= 0; });

    // Os textos sobem 40 pixels por segundo
    for (auto& t : textos) {
        t.pos.y -= 40 * dt;
        t.vida -= dt;
    }
    std::erase_if(textos, [](const TextoFlutuante& t) { return t.vida <= 0; });

    // Carta voando: o progresso vai de 0 a 1 em 0,35 segundo
    for (auto& c : cartas) c.progresso += dt / 0.35f;
    std::erase_if(cartas, [](const CartaVoando& c) { return c.progresso >= 1; });

    // O tremor e o clarao vao diminuindo ate zerar
    tremor = std::max(0.0f, tremor - 40 * dt);
    clarao = std::max(0.0f, clarao - dt);
}

// Quanto a camera deve se mexer agora para a tela tremer (valor aleatorio).
Vector2 Efeitos::deslocamentoTremor() const {
    if (tremor < 1) return {0, 0};
    int t = (int)tremor;
    return {(float)GetRandomValue(-t, t), (float)GetRandomValue(-t, t)};
}

// Desenha as cartas voando, as particulas e os textos flutuantes.
void Efeitos::desenhar() const {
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
        // A particula vai ficando transparente quando a vida dela esta acabando
        float alfa = std::min(1.0f, p.vida / p.vidaMaxima * 1.5f);
        DrawRectangle((int)p.pos.x, (int)p.pos.y, p.tamanho, p.tamanho, Fade(p.cor, alfa));
    }

    for (const auto& t : textos) {
        float alfa = std::min(1.0f, t.vida * 2);
        DrawText(t.texto.c_str(), (int)t.pos.x + 2, (int)t.pos.y + 2, 20, Fade(BLACK, alfa));
        DrawText(t.texto.c_str(), (int)t.pos.x, (int)t.pos.y, 20, Fade(t.cor, alfa));
    }
}

// Desenha o clarao vermelho por cima da tela inteira (vai ficando transparente).
void Efeitos::desenharClarao() const {
    if (clarao > 0) DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, clarao));
}
