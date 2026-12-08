// =========================================================
// main.cpp  -  IFSP Duelo de Cartas
//
// O aluno enfrenta 4 chefes (Bug, Falha de Segmentacao,
// Vazamento de Memoria e a Prova Final) usando as cartas
// dos professores. Cada carta custa cafes; o aluno tem
// 3 cafes por turno.
//
// Arquivos:
//   Jogador.hpp     -> vida, escudo, cafe (ENCAPSULAMENTO)
//   Carta.hpp       -> carta abstrata (ABSTRACAO)
//   Professores.hpp -> professores e cartas (HERANCA + POLIMORFISMO)
//   Chefes.hpp      -> os 4 chefes (HERANCA + POLIMORFISMO)
//   main.cpp        -> telas, mouse/teclado e desenho (Raylib)
// =========================================================
#include <raylib.h>

#include <memory>
#include <string>
#include <vector>

#include "Carta.hpp"
#include "Chefes.hpp"
#include "Jogador.hpp"
#include "Professores.hpp"

// ---------------- Configuracoes do jogo ------------------
const int LARGURA_TELA = 1280;
const int ALTURA_TELA = 720;
const int VIDA_DO_ALUNO = 2000;
const int CAFES_POR_TURNO = 3;
const int CARTAS_NA_MAO = 5;
const int CURA_ENTRE_CHEFES = 600;

const Color FUNDO = {20, 16, 32, 255};
const Color PAINEL = {38, 32, 58, 255};
const Rectangle BOTAO_TURNO = {1010, 330, 230, 60};

// Escreve um texto centralizado na tela
void textoCentralizado(const std::string& texto, int y, int tamanho, Color cor) {
    int largura = MeasureText(texto.c_str(), tamanho);
    DrawText(texto.c_str(), (LARGURA_TELA - largura) / 2, y, tamanho, cor);
}

// Barra de vida: fundo escuro + parte colorida proporcional ao LP
void barraDeVida(int x, int y, int largura, const Jogador& jogador, Color cor) {
    float porcentagem = (float)jogador.getLP() / jogador.getLPMaximo();
    DrawRectangle(x, y, largura, 20, BLACK);
    DrawRectangle(x, y, (int)(largura * porcentagem), 20, cor);
    DrawRectangleLines(x, y, largura, 20, WHITE);
}

// As telas do jogo
enum class Tela { Titulo, Luta, ChefeDerrotado, Vitoria, Derrota };

// =========================================================
// Classe Jogo: guarda o estado da partida e controla as telas
// =========================================================
class Jogo {
private:
    Tela tela = Tela::Titulo;
    Jogador aluno{"ALUNO", VIDA_DO_ALUNO};
    std::unique_ptr<Chefe> chefe;               // chefe atual (ponteiro para a base)
    std::vector<std::unique_ptr<Carta>> mao;    // cartas na mao (ponteiros para a base)
    int numeroDoChefe = 0;                      // 0 a 3
    std::string mensagem;                       // o que aconteceu por ultimo

    // ---------------- Regras ----------------
    void novoJogo() {
        aluno = Jogador("ALUNO", VIDA_DO_ALUNO);
        numeroDoChefe = 0;
        mao.clear();
        comecarLuta();
    }

    void comecarLuta() {
        chefe = criarChefe(numeroDoChefe);
        mensagem = chefe->getFala();
        comecarTurno();
        tela = Tela::Luta;
    }

    // Todo turno: cafe cheio e a mao completa ate 5 cartas
    void comecarTurno() {
        aluno.definirCafe(CAFES_POR_TURNO);
        while ((int)mao.size() < CARTAS_NA_MAO) {
            mao.push_back(sortearCarta());
        }
    }

    void jogarCarta(int indice) {
        Carta& carta = *mao[indice];
        if (!aluno.gastarCafe(carta.getCusto())) {
            mensagem = "Cafe insuficiente! Jogue outra carta ou termine o turno.";
            return;
        }
        // POLIMORFISMO: a mesma chamada roda o efeito da carta certa
        mensagem = carta.aplicarEfeito(aluno, *chefe);
        mao.erase(mao.begin() + indice);   // a carta sai da mao
        verificarFimDaLuta();
    }

    void terminarTurno() {
        mensagem = chefe->jogarTurno(aluno);
        aluno.zerarEscudo();   // o escudo so dura ate o ataque do chefe
        if (!verificarFimDaLuta()) comecarTurno();
    }

    // Ve se alguem perdeu. Devolve true se a luta acabou.
    bool verificarFimDaLuta() {
        if (!aluno.estaVivo()) {
            tela = Tela::Derrota;
            return true;
        }
        if (!chefe->estaVivo()) {
            tela = (numeroDoChefe == TOTAL_CHEFES - 1) ? Tela::Vitoria : Tela::ChefeDerrotado;
            return true;
        }
        return false;
    }

    // Posicao da carta numero "i" na mao (centralizadas embaixo)
    Rectangle areaDaCarta(int i) const {
        const float largura = 200, altura = 250, espaco = 16;
        float quantidade = (float)mao.size();
        float total = quantidade * largura + (quantidade - 1) * espaco;
        float x = (LARGURA_TELA - total) / 2 + i * (largura + espaco);
        return {x, 450, largura, altura};
    }

    // ---------------- Desenho ----------------
    void desenharTitulo() const {
        textoCentralizado("DUELO DE CARTAS", 110, 80, GOLD);
        textoCentralizado("IFSP", 200, 40, WHITE);
        textoCentralizado("Derrote os 4 chefes usando as cartas dos professores.", 320, 20, LIGHTGRAY);
        textoCentralizado("Clique numa carta para jogar. Cada carta custa cafes.", 355, 20, LIGHTGRAY);
        textoCentralizado("Voce tem 3 cafes por turno.", 390, 20, LIGHTGRAY);
        textoCentralizado("ESPACO (ou o botao) termina o turno e o chefe ataca.", 425, 20, LIGHTGRAY);
        if ((int)(GetTime() * 2) % 2 == 0) textoCentralizado("Aperte ENTER para comecar", 540, 20, GOLD);
    }

    void desenharLuta() const {
        // Chefe: nome, figura, vida e efeitos
        std::string titulo = "CHEFE " + std::to_string(numeroDoChefe + 1) + "/4: " + chefe->getNome();
        textoCentralizado(titulo, 16, 20, chefe->getCor());
        chefe->desenhar(LARGURA_TELA / 2 - 80, 46, 10);
        barraDeVida(440, 180, 400, *chefe, RED);
        textoCentralizado(TextFormat("%d / %d LP", chefe->getLP(), chefe->getLPMaximo()), 206, 20, WHITE);
        if (chefe->estaAtordoado()) DrawText("ATORDOADO", 860, 180, 20, ORANGE);
        if (chefe->temBiosDanificada()) DrawText("BIOS DANIFICADA", 860, 204, 20, SKYBLUE);

        // Caixa de mensagem
        DrawRectangle(40, 240, 1200, 60, PAINEL);
        DrawRectangleLines(40, 240, 1200, 60, GRAY);
        DrawText(mensagem.c_str(), 56, 260, 20, WHITE);

        // Aluno: vida, escudo e cafes
        DrawRectangle(40, 320, 560, 100, PAINEL);
        DrawText(TextFormat("VOCE   %d / %d LP", aluno.getLP(), aluno.getLPMaximo()), 56, 332, 20, WHITE);
        barraDeVida(56, 358, 400, aluno, GREEN);
        DrawText(TextFormat("ESCUDO: %d", aluno.getEscudo()), 56, 390, 20, SKYBLUE);
        DrawText(TextFormat("CAFE: %d", aluno.getCafe()), 300, 390, 20, GOLD);

        // Botao de terminar o turno
        bool mouseNoBotao = CheckCollisionPointRec(GetMousePosition(), BOTAO_TURNO);
        DrawRectangleRec(BOTAO_TURNO, mouseNoBotao ? MAROON : PAINEL);
        DrawRectangleLinesEx(BOTAO_TURNO, 3, GOLD);
        DrawText("TERMINAR TURNO", 1040, 350, 20, WHITE);
        DrawText("(ou aperte ESPACO)", 1040, 400, 10, GRAY);

        // Cartas da mao (a que esta com o mouse em cima sobe um pouco)
        for (int i = 0; i < (int)mao.size(); i++) {
            Rectangle area = areaDaCarta(i);
            if (CheckCollisionPointRec(GetMousePosition(), area)) area.y -= 20;
            bool podeJogar = mao[i]->getCusto() <= aluno.getCafe();
            mao[i]->desenhar(area, podeJogar);
        }
    }

    void desenharChefeDerrotado() const {
        textoCentralizado(chefe->getNome() + " DERROTADO!", 250, 40, GOLD);
        textoCentralizado(TextFormat("Proximo: chefe %d de 4", numeroDoChefe + 2), 330, 20, WHITE);
        textoCentralizado(TextFormat("Voce vai recuperar %d LP.", CURA_ENTRE_CHEFES), 365, 20, GREEN);
        textoCentralizado("Aperte ENTER para continuar", 460, 20, LIGHTGRAY);
    }

    void desenharFim(bool venceu) const {
        if (venceu) {
            textoCentralizado("NOTA 10!", 220, 80, GOLD);
            textoCentralizado("Voce venceu os 4 chefes!", 330, 20, WHITE);
        } else {
            textoCentralizado("FIM DE JOGO", 220, 80, RED);
            textoCentralizado(chefe->getNome() + " venceu voce.", 330, 20, WHITE);
        }
        textoCentralizado("Aperte ENTER para voltar ao inicio", 460, 20, LIGHTGRAY);
    }

public:
    // Le o mouse e o teclado (uma vez por quadro)
    void atualizar() {
        bool enter = IsKeyPressed(KEY_ENTER);

        if (tela == Tela::Titulo) {
            if (enter) novoJogo();
        } else if (tela == Tela::Luta) {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                Vector2 mouse = GetMousePosition();
                for (int i = 0; i < (int)mao.size(); i++) {
                    if (CheckCollisionPointRec(mouse, areaDaCarta(i))) {
                        jogarCarta(i);
                        return;
                    }
                }
                if (CheckCollisionPointRec(mouse, BOTAO_TURNO)) terminarTurno();
            }
            if (IsKeyPressed(KEY_SPACE)) terminarTurno();
        } else if (tela == Tela::ChefeDerrotado) {
            if (enter) {
                numeroDoChefe++;
                aluno.curar(CURA_ENTRE_CHEFES);
                comecarLuta();
            }
        } else {   // Vitoria ou Derrota
            if (enter) tela = Tela::Titulo;
        }
    }

    // Desenha a tela atual (uma vez por quadro)
    void desenhar() const {
        BeginDrawing();
        ClearBackground(FUNDO);
        if (tela == Tela::Titulo) desenharTitulo();
        else if (tela == Tela::Luta) desenharLuta();
        else if (tela == Tela::ChefeDerrotado) desenharChefeDerrotado();
        else desenharFim(tela == Tela::Vitoria);
        EndDrawing();
    }
};

int main() {
    InitWindow(LARGURA_TELA, ALTURA_TELA, "IFSP Duelo de Cartas");
    SetTargetFPS(60);

    Jogo jogo;
    while (!WindowShouldClose()) {   // fecha no X ou no ESC
        jogo.atualizar();
        jogo.desenhar();
    }

    CloseWindow();
    return 0;
}
