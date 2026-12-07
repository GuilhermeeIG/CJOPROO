#pragma once

#include <raylib.h>

#include <string>
#include <vector>

#include "Jogador.hpp"
#include "Pixel.hpp"

// =========================================================
// ABSTRACAO + HERANCA
// "Carta" e um conceito generico: toda carta tem nome, custo,
// arte, status e UM efeito. Mas nao existe "uma carta qualquer"
// no jogo — por isso a classe e abstrata (tem metodos virtuais
// puros) e nao pode ser instanciada diretamente.
//
// Hierarquia:  Carta  ->  ProfManzano  ->  FuriaDo1Porcento
//              (base)     (professor)      (carta concreta)
// =========================================================
class Carta {
protected:
    // Protegidos: as subclasses enxergam, o resto do programa nao.
    std::string nome;        // Nome da carta. Ex.: "Furia do 1%"
    std::string professor;   // Ex.: "PROF. MANZANO"
    std::string tipo;        // ATAQUE, SUPORTE, CONTROLE...
    std::string descricao;   // Texto do efeito
    int custo;               // Cafes necessarios para jogar
    int ataque;              // Status do professor (estilo jogo de cartas)
    int defesa;
    Color corTema;
    Rectangle hitbox;        // Area clicavel/desenhavel na tela

public:
    static constexpr float LARGURA = 200;
    static constexpr float ALTURA = 300;

    Carta(const std::string& nome, const std::string& professor, const std::string& tipo,
          const std::string& descricao, int custo, int ataque, int defesa, Color cor)
        : nome(nome), professor(professor), tipo(tipo), descricao(descricao),
          custo(custo), ataque(ataque), defesa(defesa), corTema(cor),
          hitbox{0, 0, LARGURA, ALTURA} {}

    // Destrutor virtual: ao destruir via ponteiro para Carta (unique_ptr<Carta>),
    // o destrutor correto da subclasse tambem e chamado. Sem isso = comportamento indefinido.
    virtual ~Carta() = default;

    const std::string& getNome() const { return nome; }
    int getCusto() const { return custo; }
    Color getCorTema() const { return corTema; }
    Rectangle getHitbox() const { return hitbox; }
    void setPosicao(float x, float y) { hitbox.x = x; hitbox.y = y; }

    // ===== POLIMORFISMO: cada carta concreta DEVE implementar =====
    // A arte da carta em pixel-art (10x10)
    virtual const std::vector<std::string>& getIcone() const = 0;
    // O efeito da carta. Retorna o texto do "Mensagem de Combate".
    virtual std::string aplicarEfeito(Jogador& aluno, Jogador& inimigo) = 0;

    // ===== Virtuais com versao padrao (subclasses PODEM sobrescrever) =====
    virtual bool ehLendaria() const { return false; }  // so aparece como recompensa
    virtual bool ehMaldicao() const { return false; }  // Aviso: sai do baralho ao ser jogada
    virtual std::string getClasseMae() const { return "Carta"; }  // usado no Raio-X

    // Desenho comum a todas as cartas, no estilo de um jogo de cartas.
    // "destacada" = mouse em cima; "jogavel" = tem cafe suficiente.
    virtual void desenhar(bool destacada, bool jogavel) const {
        int x = (int)hitbox.x, y = (int)hitbox.y;
        int w = (int)LARGURA, h = (int)ALTURA;
        Color corTexto = ColorBrightness(corTema, 0.4f);

        // Moldura: dourada nas lendarias, amarela/branca quando selecionada
        Color moldura = ehLendaria() ? Pixel::AMARELO : corTema;
        if (destacada) moldura = ehLendaria() ? WHITE : Pixel::AMARELO;
        Pixel::desenharPainel({(float)x, (float)y, (float)w, (float)h}, Pixel::PAINEL, moldura, 5);

        // Faixa do nome (nomes compridos quebram em 2 linhas)
        bool duasLinhas = MeasureText(nome.c_str(), 20) > w - 32;
        int alturaFaixa = duasLinhas ? 52 : 32;
        DrawRectangle(x + 10, y + 10, w - 20, alturaFaixa, corTema);
        Pixel::desenharTextoQuebrado(nome, x + 16, y + 16, w - 32, 20, WHITE, 22);

        // Quadro da arte (encolhe um pouco se o nome usou 2 linhas)
        int artY = y + 14 + alturaFaixa;
        int artH = y + 150 - artY;
        DrawRectangle(x + 10, artY, w - 20, artH, Pixel::ESCURO);
        DrawRectangleLines(x + 10, artY, w - 20, artH, ColorAlpha(corTema, 0.6f));
        const auto& icone = getIcone();
        int escala = artH >= 100 ? 8 : 7;
        Pixel::desenharFigura(icone, x + (w - (int)icone[0].size() * escala) / 2,
                              artY + (artH - (int)icone.size() * escala) / 2, escala);

        // Custo em cafe (canto da arte)
        Color corCusto = jogavel ? Pixel::CAFE : Color{170, 30, 40, 255};
        Pixel::desenharPainel({(float)x + 4, (float)artY - 6, 40, 40}, corCusto, Pixel::BORDA, 3);
        const char* txtCusto = TextFormat("%d", custo);
        DrawText(txtCusto, x + 24 - MeasureText(txtCusto, 20) / 2, artY + 4, 20, WHITE);

        // Professor + tipo
        DrawText(professor.c_str(), x + 14, y + 158, 10, corTexto);
        DrawText(tipo.c_str(), x + w - 14 - MeasureText(tipo.c_str(), 10), y + 158, 10, Pixel::CINZA);
        for (int px = x + 14; px < x + w - 14; px += 8) DrawRectangle(px, y + 174, 4, 2, Pixel::CINZA);

        // Descricao do efeito
        Pixel::desenharTextoQuebrado(descricao, x + 14, y + 184, w - 28, 10, Pixel::BORDA, 14);

        // Rodape com ATQ/DEF do professor (estilo Yu-Gi-Oh)
        DrawRectangle(x + 10, y + h - 34, w - 20, 24, Pixel::ESCURO);
        const char* status = TextFormat("ATQ %d / DEF %d", ataque, defesa);
        DrawText(status, x + w - 16 - MeasureText(status, 10), y + h - 27, 10, Pixel::AMARELO);
        if (ehLendaria()) DrawText("LENDARIA", x + 16, y + h - 27, 10, Pixel::AMARELO);
        if (ehMaldicao()) DrawText("MALDICAO", x + 16, y + h - 27, 10, RED);

        // Brilhinho piscando nos cantos das lendarias
        if (ehLendaria() && ((int)(GetTime() * 4)) % 2 == 0) {
            int cantos[4][2] = {{x + 2, y + 2}, {x + w - 10, y + 2}, {x + 2, y + h - 10}, {x + w - 10, y + h - 10}};
            for (auto& c : cantos) {
                DrawRectangle(c[0] + 3, c[1], 2, 8, WHITE);
                DrawRectangle(c[0], c[1] + 3, 8, 2, WHITE);
            }
        }

        // Sem cafe suficiente: carta escurecida
        if (!jogavel) DrawRectangle(x, y, w, h, Fade(BLACK, 0.45f));
    }

    // Verso da carta (usado nas pilhas de compra/descarte)
    static void desenharVerso(Rectangle r) {
        Pixel::desenharPainel(r, Color{40, 30, 90, 255}, Pixel::BORDA, 4);
        for (int yy = (int)r.y + 14; yy < r.y + r.height - 14; yy += 12) {
            for (int xx = (int)r.x + 14 + ((yy / 12) % 2) * 6; xx < r.x + r.width - 14; xx += 12) {
                DrawRectangle(xx, yy, 4, 4, Color{70, 55, 140, 255});
            }
        }
        int tx = (int)(r.x + (r.width - MeasureText("IFSP", 20)) / 2);
        DrawRectangle(tx - 6, (int)(r.y + r.height / 2 - 14), MeasureText("IFSP", 20) + 12, 28, Pixel::ESCURO);
        DrawText("IFSP", tx, (int)(r.y + r.height / 2 - 10), 20, Pixel::AMARELO);
    }
};
