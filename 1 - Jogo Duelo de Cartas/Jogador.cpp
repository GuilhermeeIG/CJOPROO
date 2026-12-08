#include "Jogador.h"

Jogador::Jogador(const std::string& nome, int lpInicial)
    : nome(nome), lp(lpInicial), lpMaximo(lpInicial) {}

// ---------- Vida ----------
const std::string& Jogador::getNome() const { return nome; }

int Jogador::getLP() const { return lp; }

int Jogador::getLPMaximo() const { return lpMaximo; }

bool Jogador::estaVivo() const { return lp > 0; }

// Unica porta de entrada para mudar a vida diretamente.
// Valor negativo = dano, positivo = cura. Retorna quanto realmente mudou.
int Jogador::alterarLP(int valor) {
    int anterior = lp;
    lp = std::clamp(lp + valor, 0, lpMaximo);
    return lp - anterior;
}

// Dano de ATAQUE: o escudo absorve primeiro. Retorna o dano que passou.
int Jogador::receberAtaque(int dano) {
    int bloqueado = std::min(escudo, dano);
    escudo -= bloqueado;
    return -alterarLP(-(dano - bloqueado));
}

// ---------- Escudo ----------
int Jogador::getEscudo() const { return escudo; }

void Jogador::ganharEscudo(int valor) { escudo += valor; }

void Jogador::zerarEscudo() { escudo = 0; }

// ---------- Cafe (energia) ----------
int Jogador::getCafe() const { return cafe; }

void Jogador::definirCafe(int valor) { cafe = valor; }

void Jogador::ganharCafe(int valor) { cafe += valor; }

bool Jogador::gastarCafe(int custo) {
    if (custo > cafe) return false;
    cafe -= custo;
    return true;
}

void Jogador::bloquearCafe(int quantidade) { cafeBloqueado += quantidade; }

int Jogador::consumirCafeBloqueado() {
    int n = cafeBloqueado;
    cafeBloqueado = 0;
    return n;
}

// ---------- Compra de cartas pedida por efeitos ----------
void Jogador::pedirCompras(int quantidade) { comprasPendentes += quantidade; }

int Jogador::consumirComprasPendentes() {
    int n = comprasPendentes;
    comprasPendentes = 0;
    return n;
}

// ---------- Preguica: proximo ataque mais fraco ----------
void Jogador::aplicarPreguica(int reducao) { reducaoProximoAtaque += reducao; }

int Jogador::getReducaoPendente() const { return reducaoProximoAtaque; }

int Jogador::calcularDanoAtaque(int danoBase) {
    int dano = std::max(0, danoBase - reducaoProximoAtaque);
    reducaoProximoAtaque = 0;
    return dano;
}

// ---------- Atordoamento: perde a vez ----------
void Jogador::atordoar(int turnos) { turnosAtordoado = std::max(turnosAtordoado, turnos); }

bool Jogador::estaAtordoado() const { return turnosAtordoado > 0; }

void Jogador::consumirAtordoamento() { if (turnosAtordoado > 0) turnosAtordoado--; }

// ---------- Corrupcao da BIOS: dano por turno ----------
void Jogador::aplicarCorrupcao(int danoPorTurno, int turnos) {
    corrupcaoDano = std::max(corrupcaoDano, danoPorTurno);
    corrupcaoTurnos = std::max(corrupcaoTurnos, turnos);  // reinicia o contador
}

int Jogador::getCorrupcaoDano() const { return corrupcaoDano; }

int Jogador::getCorrupcaoTurnos() const { return corrupcaoTurnos; }

int Jogador::processarCorrupcao() {
    if (corrupcaoTurnos <= 0) return 0;
    corrupcaoTurnos--;
    int dano = -alterarLP(-corrupcaoDano);
    if (corrupcaoTurnos == 0) corrupcaoDano = 0;
    return dano;
}
