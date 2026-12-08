#pragma once

#include <raylib.h>

#include <memory>
#include <string>
#include <vector>

#include "Baralho.h"
#include "Carta.h"
#include "Cartas.h"
#include "Efeitos.h"
#include "Inimigos.h"
#include "Jogador.h"
#include "Reliquias.h"
#include "Sons.h"

// ---------------------------------------------------------
// Configuracoes (mexa aqui para mudar a dificuldade)
// ---------------------------------------------------------
const int LARGURA_TELA = 1280;
const int ALTURA_TELA = 720;

const int LP_ALUNO = 2000;
const int CURA_ENTRE_ETAPAS = 600;   // "intervalo do cafe" depois de cada chefe
const int CAFE_POR_TURNO = 3;
const size_t TAMANHO_MAO = 5;
const int CHANCE_LENDARIA = 25;      // % de cada opcao de recompensa ser lendaria
const float DELAY_TURNO_INIMIGO = 1.3f;
const float DURACAO_MORTE_CHEFE = 1.8f;

enum class Estado {
    Titulo, ComoJogar, IntroChefe, TurnoAluno, TurnoInimigo,
    ChefeDerrotado, Recompensa, Derrota, VitoriaFinal
};

// "Foto" dos status antes de uma acao, para saber o que mudou depois
struct Retrato {
    int lpAluno, lpChefe, escudo, preguica, corrupcao;
    bool atordoado;
};

// =========================================================
// JOGO: guarda todo o estado da partida e as telas
// =========================================================
class Jogo {
private:
    Estado estado = Estado::Titulo;

    Jogador aluno{"ALUNO", LP_ALUNO};
    std::unique_ptr<Inimigo> chefe;  // ponteiro para a BASE: pode ser qualquer chefe
    Baralho baralho{criarBaralhoInicial()};
    std::vector<std::unique_ptr<Reliquia>> reliquias;
    std::vector<int> reliquiasRestantes;
    std::vector<std::unique_ptr<Carta>> opcoesRecompensa;
    const Reliquia* reliquiaNova = nullptr;

    Efeitos efeitos;
    Sons sons;
    BugDeCompilacao bugDaVitrine;  // so para desenhar na tela de titulo
    std::vector<Vector2> estrelas;
    std::vector<std::string> chamadasRaioX;

    std::string mensagem;
    int etapa = 0, turno = 0, destaque = -1, destaqueRecompensa = -1;
    int curaDoIntervalo = 0, totalCartasJogadas = 0, totalTurnos = 0;
    float cronometro = 0, cronometroDanoChefe = 0;
    int linhaReliquia = 0;  // empilha os textos das reliquias
    bool raioX = false, sair = false;

public:
    Jogo();
    bool querSair() const;

    // ===================================================== ATUALIZACAO
    void atualizar();

    // ===================================================== DESENHO
    void desenhar();

private:
    // ===================================================== FLUXO DA PARTIDA
    void novaPartida();
    void iniciarEtapa();
    void comecarLuta();
    void iniciarTurnoAluno();
    void atualizarTurnoAluno();
    void jogarCarta(int indice);
    void executarTurnoChefe();
    void chefeDerrotado();
    void derrota();
    void fimDaEtapa();
    void atualizarRecompensa();
    void proximaEtapa();

    // ===================================================== REACOES (efeitos + sons)
    Retrato tirarRetrato() const;

    // Compara antes x depois e dispara numeros, particulas, tremor e sons
    void reagir(const Retrato& antes, Color corDoGolpe);
    void textoReliquia(const std::string& msg);
    void registrarRaioX(const std::string& chamada);

    // ===================================================== MAO
    void organizarMao();

    // A carta de cima ganha (por isso o laco vai de tras pra frente)
    int cartaSobMouse() const;
    void posicionarOpcoes();

    // ===================================================== TELAS
    void desenharEstrelas() const;
    void desenharTitulo();
    void desenharComoJogar();
    void desenharLuta();
    void desenharHeader() const;
    void desenharChefe() const;
    void desenharIntencao() const;
    void desenharStatusChefe() const;
    void desenharCaixaDialogo() const;
    void desenharLinhaDeTurno() const;
    void desenharPilha(Rectangle r, size_t quantidade, const char* rotulo, bool virada) const;
    void desenharMao();

    // Etiqueta do Raio-X em cima da carta: classe real + classes-mae
    void desenharRaioXCarta(const Carta& c) const;
    Rectangle retanguloReliquia(int i) const;
    void desenharReliquias() const;
    void desenharDicaReliquia() const;
    void desenharPainelRaioX() const;
    void desenharIntroChefe() const;
    void desenharRecompensa();
    void desenharDerrota() const;
    void desenharVitoriaFinal() const;
};
