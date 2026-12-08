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
    // Construtor: sorteia a posicao das 110 estrelas do fundo.
    Jogo();

    // Verdadeiro quando o jogador clicou em SAIR (o main fecha o jogo).
    bool querSair() const;

    // ===================================================== ATUALIZACAO
    // Roda 60 vezes por segundo: le o mouse e o teclado e aplica as regras.
    // O switch faz uma coisa diferente para cada tela (Estado).
    void atualizar();

    // ===================================================== DESENHO
    // Roda 60 vezes por segundo, depois do atualizar(): apaga a tela e desenha tudo de novo.
    void desenhar();

private:
    // ===================================================== FLUXO DA PARTIDA
    // Comeca uma partida do zero: vida cheia, baralho inicial, sem reliquias, etapa 1.
    void novaPartida();

    // Prepara a luta da etapa atual: cria o chefe, arruma o baralho e mostra a fala do chefe.
    void iniciarEtapa();

    // Comeca a luta (depois da fala do chefe): ativa as reliquias de comeco de luta.
    void comecarLuta();

    // Comeco do turno do aluno: recebe 3 cafes (menos os roubados), compra ate 5
    // cartas, as reliquias agem e o chefe planeja o proximo ataque.
    void iniciarTurnoAluno();

    // Turno do aluno: ve qual carta esta embaixo do mouse e trata os cliques
    // (jogar carta, FIM DE TURNO ou ESPACO, e F9 para vencer o chefe na demonstracao).
    void atualizarTurnoAluno();

    // Joga a carta clicada: paga o cafe, aplica o efeito (polimorfismo), manda a
    // carta para o descarte e dispara as animacoes e os sons.
    void jogarCarta(int indice);

    // Turno do chefe: ele age e depois o jogo ve se alguem morreu.
    void executarTurnoChefe();

    // Chefe com vida 0: comeca a animacao de morte (explosao, tremor e som).
    void chefeDerrotado();

    // Aluno com vida 0: vai para a tela de derrota.
    void derrota();

    // Depois de vencer um chefe: cura o aluno, da uma reliquia nova e sorteia
    // 3 cartas para a recompensa. Se era o ultimo chefe, mostra a vitoria.
    void fimDaEtapa();

    // Tela de recompensa: clicar numa carta coloca ela no baralho; PULAR nao pega nenhuma.
    void atualizarRecompensa();

    // Passa para o proximo chefe.
    void proximaEtapa();

    // ===================================================== REACOES (efeitos + sons)
    // Tira uma "foto" dos numeros (vida, escudo, efeitos) antes de uma acao.
    Retrato tirarRetrato() const;

    // Compara a foto de antes com o estado de agora e dispara os efeitos certos:
    // numero de dano, particulas, tremor de tela, clarao vermelho e sons.
    void reagir(const Retrato& antes, Color corDoGolpe);

    // Mostra o texto de uma reliquia na tela (um embaixo do outro).
    void textoReliquia(const std::string& msg);

    // Guarda as 3 ultimas chamadas de metodos virtuais para o painel do Raio-X.
    void registrarRaioX(const std::string& chamada);

    // ===================================================== MAO
    // Calcula a posicao de cada carta da mao para elas ficarem centralizadas.
    void organizarMao();

    // Descobre qual carta da mao esta embaixo do mouse (-1 = nenhuma).
    // O laco vai de tras pra frente porque a carta de cima tem prioridade.
    int cartaSobMouse() const;

    // Posiciona as 3 cartas da tela de recompensa.
    void posicionarOpcoes();

    // ===================================================== TELAS
    // Desenha o ceu estrelado do fundo (algumas estrelas piscam).
    void desenharEstrelas() const;

    // Tela de titulo: nome do jogo, o Bug animado e os botoes.
    void desenharTitulo();

    // Tela de instrucoes (como jogar).
    void desenharComoJogar();

    // Desenha a tela da luta. Tudo que treme fica entre BeginMode2D e EndMode2D,
    // com uma Camera2D que se mexe um pouco por causa do tremor.
    void desenharLuta();

    // Barra de cima: vida do aluno, etapa e turno, e vida do chefe.
    void desenharHeader() const;

    // Desenha o chefe animado e os sinais dos efeitos nele (BIOS roxa, estrelinhas, Zzz).
    void desenharChefe() const;

    // Caixa PROXIMA ACAO: mostra o que o chefe vai fazer no turno dele.
    void desenharIntencao() const;

    // Lista os efeitos ativos no chefe (atordoado, BIOS corrompida e preguica).
    void desenharStatusChefe() const;

    // Caixa de mensagens no meio da tela (o que acabou de acontecer).
    void desenharCaixaDialogo() const;

    // Linha do meio: xicaras de cafe, de quem e a vez e o botao FIM DE TURNO.
    void desenharLinhaDeTurno() const;

    // Desenha uma pilha de cartas (compra ou descarte) com a quantidade embaixo.
    void desenharPilha(Rectangle r, size_t quantidade, const char* rotulo, bool virada) const;

    // Desenha as cartas da mao; a carta com o mouse em cima sobe e e desenhada por ultimo.
    void desenharMao();

    // Raio-X: etiqueta em cima da carta com a classe real e as classes mae.
    void desenharRaioXCarta(const Carta& c) const;

    // Posicao do icone da reliquia numero i (canto de cima, a esquerda).
    Rectangle retanguloReliquia(int i) const;

    // Desenha os icones das reliquias que o aluno ja ganhou.
    void desenharReliquias() const;

    // Com o mouse em cima de uma reliquia, mostra o nome e o efeito dela.
    void desenharDicaReliquia() const;

    // Painel do Raio-X (F1): classes reais do aluno e do chefe e as ultimas chamadas virtuais.
    void desenharPainelRaioX() const;

    // Tela de apresentacao do chefe (nome e fala) antes da luta.
    void desenharIntroChefe() const;

    // Tela depois de vencer um chefe: cura, reliquia nova e 3 cartas para escolher.
    void desenharRecompensa();

    // Tela de derrota, com os numeros da partida.
    void desenharDerrota() const;

    // Tela de vitoria final, com confete e os numeros da partida.
    void desenharVitoriaFinal() const;
};
