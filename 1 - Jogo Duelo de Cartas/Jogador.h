#pragma once

#include <algorithm>
#include <string>

// =========================================================
// ENCAPSULAMENTO
// Todos os dados do jogador sao privados. Ninguem de fora consegue
// fazer "aluno.lp = 9999": a vida so muda via alterarLP() /
// receberAtaque(), que garantem as regras do jogo (nunca abaixo
// de 0, nunca acima do maximo, escudo absorve dano primeiro...).
// =========================================================
class Jogador {
private:
    std::string nome;
    int lp;                        // Pontos de Vida atuais
    int lpMaximo;                  // Teto de cura

    int escudo = 0;                // Absorve dano do proximo ataque (Calmaria do Banco)
    int cafe = 0;                  // "Energia" para jogar cartas
    int comprasPendentes = 0;      // Cartas que um efeito mandou comprar

    int reducaoProximoAtaque = 0;  // Preguica (Historia Longa do Avelino)
    int turnosAtordoado = 0;       // Atordoamento (Labia Infinita do Avelino)
    int corrupcaoDano = 0;         // BIOS corrompida (Invasao do S.O. do Josivan)
    int corrupcaoTurnos = 0;

    int cafeBloqueado = 0;         // Cafe roubado pelo Vazamento de Memoria

public:
    // Construtor: cria o jogador com um nome e a vida inicial (que tambem vira a vida maxima).
    Jogador(const std::string& nome, int lpInicial);

    // Virtual porque Inimigo herda de Jogador
    virtual ~Jogador() = default;

    // ---------- Vida ----------
    // Devolve o nome (ex.: "ALUNO" ou o nome do chefe).
    const std::string& getNome() const;

    // Devolve a vida atual (LP = pontos de vida).
    int getLP() const;

    // Devolve a vida maxima (usada na barra de vida e como limite da cura).
    int getLPMaximo() const;

    // Verdadeiro enquanto a vida for maior que zero.
    bool estaVivo() const;

    // Unica forma de mudar a vida: valor negativo e dano, positivo e cura.
    // O std::clamp segura a vida entre 0 e o maximo.
    // Devolve quanto a vida mudou de verdade (ex.: curar 500 faltando 100 devolve 100).
    int alterarLP(int valor);

    // Recebe um ataque: o escudo absorve primeiro e so o resto tira vida.
    // Devolve quanto de dano passou pelo escudo.
    int receberAtaque(int dano);

    // ---------- Escudo ----------
    // Devolve o escudo atual.
    int getEscudo() const;

    // Soma escudo (cartas de defesa e reliquias).
    void ganharEscudo(int valor);

    // Apaga o escudo (acontece no fim do turno do chefe).
    void zerarEscudo();

    // ---------- Cafe (energia) ----------
    // Devolve quantos cafes (energia para jogar cartas) o aluno tem agora.
    int getCafe() const;

    // Coloca um valor fixo de cafe (usado no comeco de cada turno).
    void definirCafe(int valor);

    // Soma cafe (ex.: carta Pausa pro Joguinho).
    void ganharCafe(int valor);

    // Tenta pagar o custo de uma carta.
    // Se nao tiver cafe suficiente, devolve false e nao gasta nada.
    bool gastarCafe(int custo);

    // Guarda cafe roubado: o aluno tera menos cafe no proximo turno (Vazamento de Memoria).
    void bloquearCafe(int quantidade);

    // Devolve quantos cafes foram roubados e zera o contador.
    int consumirCafeBloqueado();

    // ---------- Compra de cartas pedida por efeitos ----------
    // Anota que o aluno deve comprar cartas (quem compra de fato e o Jogo, logo depois).
    void pedirCompras(int quantidade);

    // Devolve quantas cartas devem ser compradas e zera o contador.
    int consumirComprasPendentes();

    // ---------- Preguica: proximo ataque mais fraco ----------
    // Preguica: o proximo ataque deste jogador fica mais fraco.
    void aplicarPreguica(int reducao);

    // Devolve quanto o proximo ataque vai perder por causa da preguica.
    int getReducaoPendente() const;

    // Calcula o dano real de um ataque, ja tirando a preguica (que e gasta aqui).
    int calcularDanoAtaque(int danoBase);

    // ---------- Atordoamento: perde a vez ----------
    // Atordoa por alguns turnos: quem esta atordoado perde a vez.
    void atordoar(int turnos);

    // Verdadeiro se ainda estiver atordoado.
    bool estaAtordoado() const;

    // Gasta 1 turno de atordoamento.
    void consumirAtordoamento();

    // ---------- Corrupcao da BIOS: dano por turno ----------
    // Corrompe a BIOS: dano automatico em todo turno, durante alguns turnos.
    // Se ja estava corrompido, fica o valor mais forte.
    void aplicarCorrupcao(int danoPorTurno, int turnos);

    // Dano por turno da BIOS corrompida.
    int getCorrupcaoDano() const;

    // Quantos turnos de BIOS corrompida ainda faltam.
    int getCorrupcaoTurnos() const;

    // Aplica o dano da BIOS de 1 turno e diminui o contador.
    // Devolve o dano causado (0 se nao estava corrompido).
    int processarCorrupcao();
};
