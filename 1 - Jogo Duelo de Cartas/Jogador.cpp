// =========================================================
// Jogador.cpp: o codigo dos metodos da classe Jogador (declarada em Jogador.h).
// Vida, escudo, cafe e os efeitos (preguica, atordoamento e BIOS corrompida).
// =========================================================
#include "Jogador.h"

// Construtor: cria o jogador com um nome e a vida inicial (que tambem vira a vida maxima).
Jogador::Jogador(const std::string& nome, int lpInicial)
    : nome(nome), lp(lpInicial), lpMaximo(lpInicial) {}

// ---------- Vida ----------
// Devolve o nome (ex.: "ALUNO" ou o nome do chefe).
const std::string& Jogador::getNome() const { return nome; }

// Devolve a vida atual (LP = pontos de vida).
int Jogador::getLP() const { return lp; }

// Devolve a vida maxima (usada na barra de vida e como limite da cura).
int Jogador::getLPMaximo() const { return lpMaximo; }

// Verdadeiro enquanto a vida for maior que zero.
bool Jogador::estaVivo() const { return lp > 0; }

// Unica forma de mudar a vida: valor negativo e dano, positivo e cura.
// O std::clamp segura a vida entre 0 e o maximo.
// Devolve quanto a vida mudou de verdade (ex.: curar 500 faltando 100 devolve 100).
int Jogador::alterarLP(int valor) {
    int anterior = lp;
    lp = std::clamp(lp + valor, 0, lpMaximo);
    return lp - anterior;
}

// Recebe um ataque: o escudo absorve primeiro e so o resto tira vida.
// Devolve quanto de dano passou pelo escudo.
int Jogador::receberAtaque(int dano) {
    // O escudo bloqueia ate o valor que ele tem; o resto vira dano na vida
    int bloqueado = std::min(escudo, dano);
    escudo -= bloqueado;
    return -alterarLP(-(dano - bloqueado));
}

// ---------- Escudo ----------
// Devolve o escudo atual.
int Jogador::getEscudo() const { return escudo; }

// Soma escudo (cartas de defesa e reliquias).
void Jogador::ganharEscudo(int valor) { escudo += valor; }

// Apaga o escudo (acontece no fim do turno do chefe).
void Jogador::zerarEscudo() { escudo = 0; }

// ---------- Cafe (energia) ----------
// Devolve quantos cafes (energia para jogar cartas) o aluno tem agora.
int Jogador::getCafe() const { return cafe; }

// Coloca um valor fixo de cafe (usado no comeco de cada turno).
void Jogador::definirCafe(int valor) { cafe = valor; }

// Soma cafe (ex.: carta Pausa pro Joguinho).
void Jogador::ganharCafe(int valor) { cafe += valor; }

// Tenta pagar o custo de uma carta.
// Se nao tiver cafe suficiente, devolve false e nao gasta nada.
bool Jogador::gastarCafe(int custo) {
    if (custo > cafe) return false;
    cafe -= custo;
    return true;
}

// Guarda cafe roubado: o aluno tera menos cafe no proximo turno (Vazamento de Memoria).
void Jogador::bloquearCafe(int quantidade) { cafeBloqueado += quantidade; }

// Devolve quantos cafes foram roubados e zera o contador.
int Jogador::consumirCafeBloqueado() {
    int n = cafeBloqueado;
    cafeBloqueado = 0;
    return n;
}

// ---------- Compra de cartas pedida por efeitos ----------
// Anota que o aluno deve comprar cartas (quem compra de fato e o Jogo, logo depois).
void Jogador::pedirCompras(int quantidade) { comprasPendentes += quantidade; }

// Devolve quantas cartas devem ser compradas e zera o contador.
int Jogador::consumirComprasPendentes() {
    int n = comprasPendentes;
    comprasPendentes = 0;
    return n;
}

// ---------- Preguica: proximo ataque mais fraco ----------
// Preguica: o proximo ataque deste jogador fica mais fraco.
void Jogador::aplicarPreguica(int reducao) { reducaoProximoAtaque += reducao; }

// Devolve quanto o proximo ataque vai perder por causa da preguica.
int Jogador::getReducaoPendente() const { return reducaoProximoAtaque; }

// Calcula o dano real de um ataque, ja tirando a preguica (que e gasta aqui).
int Jogador::calcularDanoAtaque(int danoBase) {
    int dano = std::max(0, danoBase - reducaoProximoAtaque);
    reducaoProximoAtaque = 0;
    return dano;
}

// ---------- Atordoamento: perde a vez ----------
// Atordoa por alguns turnos: quem esta atordoado perde a vez.
void Jogador::atordoar(int turnos) { turnosAtordoado = std::max(turnosAtordoado, turnos); }

// Verdadeiro se ainda estiver atordoado.
bool Jogador::estaAtordoado() const { return turnosAtordoado > 0; }

// Gasta 1 turno de atordoamento.
void Jogador::consumirAtordoamento() { if (turnosAtordoado > 0) turnosAtordoado--; }

// ---------- Corrupcao da BIOS: dano por turno ----------
// Corrompe a BIOS: dano automatico em todo turno, durante alguns turnos.
// Se ja estava corrompido, fica o valor mais forte.
void Jogador::aplicarCorrupcao(int danoPorTurno, int turnos) {
    corrupcaoDano = std::max(corrupcaoDano, danoPorTurno);
    corrupcaoTurnos = std::max(corrupcaoTurnos, turnos);  // reinicia o contador
}

// Dano por turno da BIOS corrompida.
int Jogador::getCorrupcaoDano() const { return corrupcaoDano; }

// Quantos turnos de BIOS corrompida ainda faltam.
int Jogador::getCorrupcaoTurnos() const { return corrupcaoTurnos; }

// Aplica o dano da BIOS de 1 turno e diminui o contador.
// Devolve o dano causado (0 se nao estava corrompido).
int Jogador::processarCorrupcao() {
    if (corrupcaoTurnos <= 0) return 0;
    corrupcaoTurnos--;
    int dano = -alterarLP(-corrupcaoDano);
    if (corrupcaoTurnos == 0) corrupcaoDano = 0;
    return dano;
}
