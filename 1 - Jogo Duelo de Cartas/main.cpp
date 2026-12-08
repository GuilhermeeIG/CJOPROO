// =========================================================
// IFSP Duelo de Cartas
// C++23 + Raylib — trabalho de POO (Abstracao, Heranca,
// Polimorfismo e Encapsulamento). Jogo de cartas 2D em pixel-art,
// desenhado e "tocado" so com codigo (sem imagens nem audios).
// =========================================================
#include <raylib.h>

#include <algorithm>
#include <cmath>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

#include "Baralho.hpp"
#include "Carta.hpp"
#include "Cartas.hpp"
#include "Efeitos.hpp"
#include "Inimigos.hpp"
#include "Jogador.hpp"
#include "Pixel.hpp"
#include "RaioX.hpp"
#include "Reliquias.hpp"
#include "Sons.hpp"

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

// Posicoes da tela de luta
const float MAO_X = 130, MAO_LARGURA = 1020, MAO_Y = 400, SUBIDA_DESTAQUE = 30;
const Rectangle BOTAO_FIM_TURNO = {970, 296, 180, 40};
const Rectangle PILHA_COMPRA = {16, 440, 100, 150};
const Rectangle PILHA_DESCARTE = {1164, 440, 100, 150};
const Rectangle CAIXA_INTENCAO = {304, 88, 236, 104};
const Rectangle PAINEL_RAIO_X = {16, 108, 280, 108};
const Vector2 CENTRO_CHEFE = {640, 140};
const Vector2 CENTRO_ALUNO = {220, 50};

// Botoes das outras telas
const Rectangle BOTAO_JOGAR = {490, 420, 300, 50};
const Rectangle BOTAO_COMO_JOGAR = {490, 484, 300, 50};
const Rectangle BOTAO_SAIR = {490, 548, 300, 50};
const Rectangle BOTAO_VOLTAR = {540, 616, 200, 44};
const Rectangle BOTAO_PULAR = {565, 600, 150, 44};
const Rectangle BOTAO_DE_NOVO = {390, 430, 240, 50};
const Rectangle BOTAO_MENU = {650, 430, 240, 50};

enum class Estado {
    Titulo, ComoJogar, IntroChefe, TurnoAluno, TurnoInimigo,
    ChefeDerrotado, Recompensa, Derrota, VitoriaFinal
};

// ---------------------------------------------------------
// Pequenos utilitarios de interface
// ---------------------------------------------------------
void textoCentro(const std::string& texto, int y, int fonte, Color cor, int centroX = LARGURA_TELA / 2,
                 int larguraMax = LARGURA_TELA - 40) {
    fonte = Pixel::fonteQueCabe(texto, fonte, larguraMax);
    DrawText(texto.c_str(), centroX - MeasureText(texto.c_str(), fonte) / 2, y, fonte, cor);
}

bool mouseEm(Rectangle r) { return CheckCollisionPointRec(GetMousePosition(), r); }
bool clicouEm(Rectangle r) { return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseEm(r); }

void desenharBotao(Rectangle r, const char* texto, Color borda) {
    bool emCima = mouseEm(r);
    Pixel::desenharPainel(r, emCima ? Color{70, 60, 100, 255} : Pixel::PAINEL, emCima ? Pixel::AMARELO : borda, 4);
    textoCentro(texto, (int)(r.y + r.height / 2 - 10), 20, WHITE, (int)(r.x + r.width / 2));
}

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
    Jogo() {
        for (int i = 0; i < 110; i++) {
            estrelas.push_back({(float)GetRandomValue(0, LARGURA_TELA / 4) * 4,
                                (float)GetRandomValue(0, ALTURA_TELA / 4) * 4});
        }
    }

    bool querSair() const { return sair; }

    // ===================================================== ATUALIZACAO
    void atualizar() {
        float dt = GetFrameTime();
        efeitos.atualizar(dt);
        if (cronometroDanoChefe > 0) cronometroDanoChefe -= dt;

        if (IsKeyPressed(KEY_F1)) {
            raioX = !raioX;
            sons.tocar(Sons::Clique);
        }
        if (IsKeyPressed(KEY_M)) sons.alternarMudo();

        switch (estado) {
            case Estado::Titulo:
                if (clicouEm(BOTAO_JOGAR) || IsKeyPressed(KEY_ENTER)) { sons.tocar(Sons::Clique); novaPartida(); }
                else if (clicouEm(BOTAO_COMO_JOGAR)) { sons.tocar(Sons::Clique); estado = Estado::ComoJogar; }
                else if (clicouEm(BOTAO_SAIR)) sair = true;
                break;

            case Estado::ComoJogar:
                if (clicouEm(BOTAO_VOLTAR) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
                    sons.tocar(Sons::Clique);
                    estado = Estado::Titulo;
                }
                break;

            case Estado::IntroChefe:
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                    sons.tocar(Sons::Clique);
                    comecarLuta();
                }
                break;

            case Estado::TurnoAluno:
                atualizarTurnoAluno();
                break;

            case Estado::TurnoInimigo:
                cronometro -= dt;
                if (cronometro <= 0) executarTurnoChefe();
                break;

            case Estado::ChefeDerrotado:
                cronometro -= dt;
                if (cronometro <= 0) fimDaEtapa();
                break;

            case Estado::Recompensa:
                atualizarRecompensa();
                break;

            case Estado::Derrota:
            case Estado::VitoriaFinal:
                if (estado == Estado::VitoriaFinal && GetRandomValue(0, 4) == 0) efeitos.confete(3);
                if (clicouEm(BOTAO_DE_NOVO) || IsKeyPressed(KEY_ENTER)) {
                    sons.tocar(Sons::Clique);
                    novaPartida();
                } else if (clicouEm(BOTAO_MENU) || IsKeyPressed(KEY_ESCAPE)) {
                    sons.tocar(Sons::Clique);
                    efeitos.limpar();
                    estado = Estado::Titulo;
                }
                break;
        }
    }

    // ===================================================== DESENHO
    void desenhar() {
        BeginDrawing();
        ClearBackground(Pixel::FUNDO);
        if (estado == Estado::Titulo) desenharTitulo();
        else if (estado == Estado::ComoJogar) desenharComoJogar();
        else desenharLuta();
        EndDrawing();
    }

private:
    // ===================================================== FLUXO DA PARTIDA
    void novaPartida() {
        aluno = Jogador("ALUNO", LP_ALUNO);
        baralho = Baralho(criarBaralhoInicial());
        reliquias.clear();
        reliquiasRestantes.clear();
        for (int i = 0; i < TOTAL_RELIQUIAS; i++) reliquiasRestantes.push_back(i);
        chamadasRaioX.clear();
        efeitos.limpar();
        etapa = 0;
        totalCartasJogadas = totalTurnos = 0;
        iniciarEtapa();
    }

    void iniciarEtapa() {
        chefe = criarChefe(etapa);
        baralho.removerMaldicoes();
        baralho.reiniciar();
        aluno.zerarEscudo();
        aluno.consumirCafeBloqueado();
        aluno.consumirComprasPendentes();
        aluno.definirCafe(0);
        turno = 0;
        destaque = -1;
        mensagem = chefe->getFalaEntrada();
        estado = Estado::IntroChefe;
    }

    void comecarLuta() {
        linhaReliquia = 0;
        for (auto& r : reliquias) {
            Reliquia& rel = *r;
            std::string msg = rel.aoIniciarLuta(aluno);  // POLIMORFISMO (reliquia)
            if (!msg.empty()) {
                registrarRaioX(nomeDaClasse(typeid(rel)) + "::aoIniciarLuta()");
                textoReliquia(msg);
            }
        }
        mensagem = "A luta comecou! Gaste seus cafes jogando cartas e clique em FIM DE TURNO.";
        iniciarTurnoAluno();
    }

    void iniciarTurnoAluno() {
        turno++;
        totalTurnos++;

        int bloqueado = aluno.consumirCafeBloqueado();
        aluno.definirCafe(std::max(0, CAFE_POR_TURNO - bloqueado));
        if (bloqueado > 0) efeitos.texto(TextFormat("-%d CAFE (vazamento!)", bloqueado), {130, 270}, Pixel::CAFE);

        baralho.comprarAte(TAMANHO_MAO);

        for (auto& r : reliquias) {
            Reliquia& rel = *r;
            std::string msg = rel.aoIniciarTurno(aluno, turno);  // POLIMORFISMO (reliquia)
            if (!msg.empty()) {
                registrarRaioX(nomeDaClasse(typeid(rel)) + "::aoIniciarTurno()");
                textoReliquia(msg);
            }
        }
        baralho.comprar(aluno.consumirComprasPendentes());
        linhaReliquia = 0;

        Inimigo& c = *chefe;
        std::string evento = c.iniciarTurno();  // POLIMORFISMO (chefe planeja)
        registrarRaioX(nomeDaClasse(typeid(c)) + "::planejar()");
        if (!evento.empty()) {
            mensagem = evento;
            sons.tocar(Sons::Fase2);
            efeitos.tremer(12);
            efeitos.explosao(CENTRO_CHEFE, ORANGE, 50, 400);
        }
        estado = Estado::TurnoAluno;
    }

    void atualizarTurnoAluno() {
        organizarMao();
        destaque = cartaSobMouse();
        bool clicou = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // F9: modo demonstracao (para pular chefes na apresentacao)
        if (IsKeyPressed(KEY_F9)) {
            Retrato antes = tirarRetrato();
            chefe->alterarLP(-chefe->getLP());
            mensagem = "MODO DEMONSTRACAO: chefe derrotado na hora!";
            reagir(antes, Pixel::AMARELO);
            chefeDerrotado();
            return;
        }

        if (clicou && destaque >= 0) {
            jogarCarta(destaque);
        } else if ((clicou && mouseEm(BOTAO_FIM_TURNO)) || IsKeyPressed(KEY_SPACE)) {
            sons.tocar(Sons::Clique);
            destaque = -1;
            cronometro = DELAY_TURNO_INIMIGO;
            mensagem = "Voce encerrou o turno. " + chefe->getNome() + " esta agindo...";
            estado = Estado::TurnoInimigo;
        }
    }

    void jogarCarta(int indice) {
        Carta& carta = *baralho.getMao()[indice];
        if (!aluno.gastarCafe(carta.getCusto())) {
            mensagem = TextFormat("Cafe insuficiente! '%s' custa %d cafe(s). Clique em FIM DE TURNO.",
                             carta.getNome().c_str(), carta.getCusto());
            sons.tocar(Sons::Erro);
            efeitos.tremer(3);
            return;
        }

        Retrato antes = tirarRetrato();
        Rectangle origem = carta.getHitbox();
        origem.y -= SUBIDA_DESTAQUE;
        std::vector<std::string> icone = carta.getIcone();
        Color cor = carta.getCorTema();
        bool maldicao = carta.ehMaldicao();

        // >>> CHAMADA POLIMORFICA: cada carta executa o SEU efeito <<<
        mensagem = carta.aplicarEfeito(aluno, *chefe);
        registrarRaioX(nomeDaClasse(typeid(carta)) + "::aplicarEfeito()");
        totalCartasJogadas++;

        if (maldicao) baralho.exaurirDaMao(indice);  // Aviso some de vez
        else baralho.descartarDaMao(indice);
        destaque = -1;
        baralho.comprar(aluno.consumirComprasPendentes());

        bool afetouChefe = chefe->getLP() != antes.lpChefe || chefe->estaAtordoado() != antes.atordoado ||
                           chefe->getCorrupcaoTurnos() != antes.corrupcao ||
                           chefe->getReducaoPendente() != antes.preguica;
        efeitos.cartaVoando(icone, cor, origem, afetouChefe ? CENTRO_CHEFE : CENTRO_ALUNO);
        sons.tocar(Sons::JogarCarta);
        reagir(antes, cor);

        if (!chefe->estaVivo()) chefeDerrotado();
        else if (!aluno.estaVivo()) derrota();
    }

    void executarTurnoChefe() {
        Retrato antes = tirarRetrato();
        Inimigo& c = *chefe;
        mensagem = c.jogarTurno(aluno, baralho);
        if (antes.atordoado) registrarRaioX("Inimigo::jogarTurno() -> atordoado!");
        else if (c.estaVivo()) registrarRaioX(nomeDaClasse(typeid(c)) + "::executarAcao()");
        reagir(antes, Pixel::ROXO);

        if (!c.estaVivo()) chefeDerrotado();
        else if (!aluno.estaVivo()) derrota();
        else iniciarTurnoAluno();
    }

    void chefeDerrotado() {
        estado = Estado::ChefeDerrotado;
        cronometro = DURACAO_MORTE_CHEFE;
        destaque = -1;
        mensagem = chefe->getNome() + " foi derrotado!";
        efeitos.explosao(CENTRO_CHEFE, chefe->getCorTema(), 90, 520);
        efeitos.tremer(14);
        sons.tocar(Sons::ChefeDerrotado);
    }

    void derrota() {
        estado = Estado::Derrota;
        destaque = -1;
        efeitos.tremer(16);
        sons.tocar(Sons::Derrota);
    }

    void fimDaEtapa() {
        if (etapa == TOTAL_ETAPAS - 1) {
            estado = Estado::VitoriaFinal;
            sons.tocar(Sons::VitoriaFinal);
            efeitos.confete(150);
            return;
        }

        curaDoIntervalo = aluno.alterarLP(CURA_ENTRE_ETAPAS);

        reliquiaNova = nullptr;
        if (!reliquiasRestantes.empty()) {
            int k = GetRandomValue(0, (int)reliquiasRestantes.size() - 1);
            reliquias.push_back(criarReliquia(reliquiasRestantes[k]));
            reliquiasRestantes.erase(reliquiasRestantes.begin() + k);
            reliquiaNova = reliquias.back().get();
        }

        // 3 opcoes de carta diferentes (com chance de lendaria)
        std::vector<int> ids;
        while (ids.size() < 3) {
            int id = GetRandomValue(1, 100) <= CHANCE_LENDARIA ? GetRandomValue(CARTAS_COMUNS, CARTAS_TOTAL - 1)
                                                               : GetRandomValue(0, CARTAS_COMUNS - 1);
            if (!std::ranges::contains(ids, id)) ids.push_back(id);  // C++23: "a lista ja contem?"
        }
        opcoesRecompensa.clear();
        for (int id : ids) opcoesRecompensa.push_back(criarCarta(id));

        estado = Estado::Recompensa;
        sons.tocar(Sons::Recompensa);
    }

    void atualizarRecompensa() {
        posicionarOpcoes();
        destaqueRecompensa = -1;
        for (int k = 0; k < (int)opcoesRecompensa.size(); k++) {
            Rectangle r = opcoesRecompensa[k]->getHitbox();
            r.y -= 16;
            r.height += 16;
            if (mouseEm(r)) destaqueRecompensa = k;
        }
        if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

        if (destaqueRecompensa >= 0) {
            sons.tocar(Sons::Cura);
            baralho.adicionarNaCompra(std::move(opcoesRecompensa[destaqueRecompensa]));
            proximaEtapa();
        } else if (mouseEm(BOTAO_PULAR)) {
            sons.tocar(Sons::Clique);
            proximaEtapa();
        }
    }

    void proximaEtapa() {
        opcoesRecompensa.clear();
        etapa++;
        iniciarEtapa();
    }

    // ===================================================== REACOES (efeitos + sons)
    Retrato tirarRetrato() const {
        return {aluno.getLP(), chefe->getLP(), aluno.getEscudo(), chefe->getReducaoPendente(),
                chefe->getCorrupcaoTurnos(), chefe->estaAtordoado()};
    }

    // Compara antes x depois e dispara numeros, particulas, tremor e sons
    void reagir(const Retrato& antes, Color corDoGolpe) {
        int dChefe = chefe->getLP() - antes.lpChefe;
        int dAluno = aluno.getLP() - antes.lpAluno;
        int dEscudo = aluno.getEscudo() - antes.escudo;

        if (dChefe < 0) {
            efeitos.texto(TextFormat("%d", dChefe), {CENTRO_CHEFE.x + GetRandomValue(-40, 40), 110}, RED);
            efeitos.explosao(CENTRO_CHEFE, corDoGolpe, 12 + std::min(30, -dChefe / 20));
            efeitos.tremer(-dChefe >= 400 ? 8 : 4);
            cronometroDanoChefe = 0.35f;
            sons.tocar(Sons::DanoChefe);
        }
        if (dAluno < 0) {
            efeitos.texto(TextFormat("%d LP", dAluno), {60, 140}, RED);
            efeitos.tremer(10);
            efeitos.piscarVermelho(0.3f);
            sons.tocar(Sons::DanoAluno);
        } else if (dAluno > 0) {
            efeitos.texto(TextFormat("+%d LP", dAluno), {60, 140}, GREEN);
            efeitos.brilhoSubindo({20, 30, 400, 30}, GREEN, 25);
            sons.tocar(Sons::Cura);
        }
        if (dEscudo > 0) {
            efeitos.texto(TextFormat("+%d ESCUDO", dEscudo), {60, 170}, Pixel::AZUL);
            efeitos.brilhoSubindo({20, 30, 400, 30}, Pixel::AZUL, 25);
            sons.tocar(Sons::Escudo);
        }
        if (!antes.atordoado && chefe->estaAtordoado()) {
            efeitos.texto("ATORDOADO!", {CENTRO_CHEFE.x - 60, 190}, Pixel::AMARELO);
            sons.tocar(Sons::Atordoar);
        }
        if (chefe->getCorrupcaoTurnos() > antes.corrupcao) {
            efeitos.explosao(CENTRO_CHEFE, Pixel::ROXO, 30, 200);
        }
        if (chefe->getReducaoPendente() > antes.preguica) {
            efeitos.texto("PREGUICA!", {CENTRO_CHEFE.x - 50, 190}, ORANGE);
        }
    }

    void textoReliquia(const std::string& msg) {
        efeitos.texto(msg, {900, 170.0f + 26 * linhaReliquia++}, Pixel::AMARELO);
    }

    void registrarRaioX(const std::string& chamada) {
        chamadasRaioX.push_back(chamada);
        if (chamadasRaioX.size() > 3) chamadasRaioX.erase(chamadasRaioX.begin());
    }

    // ===================================================== MAO
    void organizarMao() {
        const auto& mao = baralho.getMao();
        size_t n = mao.size();
        if (n == 0) return;
        float passo = n > 1 ? std::min(Carta::LARGURA + 12, (MAO_LARGURA - Carta::LARGURA) / (n - 1)) : 0;
        float larguraTotal = Carta::LARGURA + passo * (n - 1);
        float x0 = MAO_X + (MAO_LARGURA - larguraTotal) / 2;
        for (size_t i = 0; i < n; i++) mao[i]->setPosicao(x0 + passo * i, MAO_Y);
    }

    // A carta de cima ganha (por isso o laco vai de tras pra frente)
    int cartaSobMouse() const {
        const auto& mao = baralho.getMao();
        for (int i = (int)mao.size() - 1; i >= 0; i--) {
            Rectangle r = mao[i]->getHitbox();
            if (i == destaque) { r.y -= SUBIDA_DESTAQUE; r.height += SUBIDA_DESTAQUE; }
            if (mouseEm(r)) return i;
        }
        return -1;
    }

    void posicionarOpcoes() {
        for (size_t k = 0; k < opcoesRecompensa.size(); k++) {
            opcoesRecompensa[k]->setPosicao(300 + k * 240.0f, 236);
        }
    }

    // ===================================================== TELAS
    void desenharEstrelas() const {
        for (size_t i = 0; i < estrelas.size(); i++) {
            bool brilha = ((int)(GetTime() * 2) + (int)i) % 9 == 0;
            DrawRectangle((int)estrelas[i].x, (int)estrelas[i].y, brilha ? 4 : 2, brilha ? 4 : 2,
                          brilha ? Pixel::BORDA : Color{70, 64, 96, 255});
        }
    }

    void desenharTitulo() {
        desenharEstrelas();
        textoCentro("DUELO DE CARTAS", 54 + 6, 80, Color{70, 30, 100, 255});
        textoCentro("DUELO DE CARTAS", 54, 80, Pixel::AMARELO);
        textoCentro("IFSP", 150, 40, Pixel::BORDA);

        int quadro = (int)(GetTime() / 0.4);
        Pixel::desenharFigura(bugDaVitrine.getFigura(quadro), 560, 226, 10);

        // Os 4 professores
        struct Vitrine { const char* nome; Color cor; const std::vector<std::string>& icone; float x; };
        const Vitrine profs[] = {
            {"MANZANO", RED, FuriaDo1Porcento().getIcone(), 130},
            {"AVELINO", ORANGE, LabiaInfinita().getIcone(), 300},
            {"JOSIVAN", BLUE, DDoSSilencioso().getIcone(), 830},
            {"PAULO", GREEN, PausaProJoguinho().getIcone(), 1000},
        };
        for (const auto& p : profs) {
            int sobe = (int)(std::sin(GetTime() * 2 + p.x) * 4);
            Rectangle r = {p.x, 210.0f + sobe, 150, 170};
            Pixel::desenharPainel(r, Pixel::PAINEL, p.cor, 5);
            Pixel::desenharFigura(p.icone, (int)r.x + 35, (int)r.y + 22, 8);
            textoCentro(p.nome, (int)r.y + 130, 20, WHITE, (int)(r.x + r.width / 2));
        }

        desenharBotao(BOTAO_JOGAR, "JOGAR", GREEN);
        desenharBotao(BOTAO_COMO_JOGAR, "COMO JOGAR", Pixel::BORDA);
        desenharBotao(BOTAO_SAIR, "SAIR", RED);

        textoCentro(TextFormat("F1: Raio-X da POO     M: som %s", sons.estaMudo() ? "DESLIGADO" : "LIGADO"), 630, 10,
                    Pixel::CINZA);
        textoCentro("Trabalho de POO em C++ com Raylib - IFSP Campos do Jordao", 660, 10, Pixel::CINZA);
    }

    void desenharComoJogar() {
        desenharEstrelas();
        Pixel::desenharPainel({120, 30, 1040, 650}, Pixel::PAINEL, Pixel::BORDA, 6);
        textoCentro("COMO JOGAR", 56, 40, Pixel::AMARELO);
        const char* linhas[] = {
            "- Todo turno voce recebe 3 CAFES e compra ate ter 5 cartas.",
            "- Cada carta custa cafe (numero no canto). Clique para jogar.",
            "- Acabou? Clique em FIM DE TURNO (ou aperte ESPACO).",
            "- A caixa PROXIMA ACAO mostra o que o chefe vai fazer.",
            "- Venca os 4 chefes: Bug, Falha, Vazamento e Prova Final.",
            "- Cada vitoria: +600 LP, uma RELIQUIA e 1 carta nova.",
            "- Cartas LENDARIAS (borda dourada) so vem como recompensa.",
            "- AVISOS entopem a mao: jogue-os para tira-los do baralho.",
            "- Combo: Labia Infinita (atordoa) + Zero Cortado (dano x2).",
        };
        int y = 120;
        for (const char* l : linhas) {
            DrawText(l, 170, y, 20, WHITE);
            y += 36;
        }
        y += 10;
        DrawText("F1: Raio-X da POO (mostra as classes e as chamadas virtuais)", 170, y, 20, Pixel::AMARELO);
        DrawText("M: liga/desliga o som     F9: modo demonstracao (vence o chefe)", 170, y + 36, 20, Pixel::CINZA);
        desenharBotao(BOTAO_VOLTAR, "VOLTAR", Pixel::BORDA);
    }

    void desenharLuta() {
        if (estado != Estado::TurnoAluno) organizarMao();

        Camera2D camera = {};
        camera.offset = efeitos.deslocamentoTremor();
        camera.zoom = 1.0f;
        BeginMode2D(camera);
        desenharEstrelas();
        desenharHeader();
        desenharChefe();
        desenharIntencao();
        desenharStatusChefe();
        desenharCaixaDialogo();
        desenharLinhaDeTurno();
        desenharPilha(PILHA_COMPRA, baralho.tamanhoCompra(), "COMPRA", true);
        desenharPilha(PILHA_DESCARTE, baralho.tamanhoDescarte(), "DESCARTE", false);
        desenharMao();
        desenharReliquias();
        EndMode2D();

        efeitos.desenharClarao();
        if (raioX) desenharPainelRaioX();

        switch (estado) {
            case Estado::IntroChefe: desenharIntroChefe(); break;
            case Estado::Recompensa: desenharRecompensa(); break;
            case Estado::Derrota: desenharDerrota(); break;
            case Estado::VitoriaFinal: desenharVitoriaFinal(); break;
            default: break;
        }

        efeitos.desenhar();
        desenharDicaReliquia();
    }

    void desenharHeader() const {
        Pixel::desenharPainel({4, 4, LARGURA_TELA - 8.0f, 64}, Pixel::PAINEL, Pixel::BORDA);
        textoCentro(TextFormat("ETAPA %d/%d", etapa + 1, TOTAL_ETAPAS), 14, 20, Pixel::AMARELO);
        textoCentro(TextFormat("TURNO %d", turno), 42, 10, Pixel::CINZA);

        DrawText(TextFormat("ALUNO  %d/%d", aluno.getLP(), aluno.getLPMaximo()), 20, 14, 20, Pixel::BORDA);
        if (aluno.getEscudo() > 0) DrawText(TextFormat("ESCUDO %d", aluno.getEscudo()), 250, 18, 10, Pixel::AZUL);
        Color corAluno = aluno.getLP() * 4 <= aluno.getLPMaximo() ? RED : GREEN;
        Pixel::desenharBarraVida(20, 40, 400, aluno.getLP(), aluno.getLPMaximo(), corAluno);

        const char* txt = TextFormat("%s  %d/%d", chefe->getNome().c_str(), chefe->getLP(), chefe->getLPMaximo());
        DrawText(txt, LARGURA_TELA - 20 - MeasureText(txt, 20), 14, 20, Pixel::BORDA);
        Pixel::desenharBarraVida(LARGURA_TELA - 420, 40, 400, chefe->getLP(), chefe->getLPMaximo(), RED);
    }

    void desenharChefe() const {
        const int escala = 10, largura = 16 * escala;
        int x = (LARGURA_TELA - largura) / 2;
        int y = 80;
        double t = GetTime();

        Color tinta = cronometroDanoChefe > 0 ? WHITE : BLANK;
        if (cronometroDanoChefe > 0) x += GetRandomValue(-1, 1) * escala / 2;
        if (estado == Estado::ChefeDerrotado) {  // pisca, afunda e some
            float a = cronometro / DURACAO_MORTE_CHEFE;
            tinta = Fade(((int)(cronometro * 10)) % 2 == 0 ? WHITE : chefe->getCorTema(), a);
            y += (int)((DURACAO_MORTE_CHEFE - cronometro) * 20);
        }
        bool morto = estado == Estado::ChefeDerrotado || estado == Estado::Recompensa || estado == Estado::VitoriaFinal;

        if (!morto || estado == Estado::ChefeDerrotado) {
            DrawRectangle(x + 20, 80 + 12 * escala + 2, largura - 40, 6, Pixel::ESCURO);
            Pixel::desenharFigura(chefe->getFigura((int)(t / 0.4)), x, y, escala, tinta);
        }
        if (morto) return;

        if (chefe->getCorrupcaoTurnos() > 0) {  // falha visual roxa da BIOS
            for (int i = 0; i < 6; i++) {
                DrawRectangle(x + GetRandomValue(3, 12) * escala, y + GetRandomValue(3, 10) * escala,
                              escala * GetRandomValue(1, 2), escala / 2, Fade(Pixel::ROXO, 0.8f));
            }
        }
        if (chefe->estaAtordoado()) {  // estrelinhas girando
            for (int k = 0; k < 3; k++) {
                double ang = t * 4 + k * 2.094;
                int sx = LARGURA_TELA / 2 + (int)(std::cos(ang) * 70);
                int sy = y + 4 + (int)(std::sin(ang) * 10);
                DrawRectangle(sx - 2, sy - 6, 4, 12, Pixel::AMARELO);
                DrawRectangle(sx - 6, sy - 2, 12, 4, Pixel::AMARELO);
            }
        }
        if (chefe->getReducaoPendente() > 0) {  // Zzz
            int sobe = ((int)(t * 2)) % 3 * 6;
            DrawText("Z", x + largura + 8, y + 30 - sobe, 20, Pixel::AMARELO);
            DrawText("z", x + largura + 28, y + 10 - sobe, 20, Pixel::AMARELO);
        }

        if (raioX) {
            const Inimigo& c = *chefe;
            textoCentro(nomeDaClasse(typeid(c)) + " : Inimigo : Jogador", 208, 10, Pixel::AMARELO);
        } else {
            textoCentro(chefe->getNome(), 208, 10, Pixel::CINZA);
        }
    }

    void desenharIntencao() const {
        if (estado != Estado::TurnoAluno && estado != Estado::TurnoInimigo) return;
        const Intencao& in = chefe->getIntencao();
        if (in.acao.empty()) return;

        Rectangle r = CAIXA_INTENCAO;
        int cx = (int)(r.x + r.width / 2);
        Pixel::desenharPainel(r, Pixel::ESCURO, chefe->getCorTema(), 4);
        textoCentro("PROXIMA ACAO", (int)r.y + 10, 10, Pixel::CINZA, cx);

        if (chefe->estaAtordoado()) {
            textoCentro("ATORDOADO", (int)r.y + 28, 20, Pixel::AMARELO, cx, (int)r.width - 16);
            textoCentro("vai perder a vez!", (int)r.y + 58, 10, Pixel::BORDA, cx);
            return;
        }
        textoCentro(in.acao, (int)r.y + 28, 20, in.dano > 0 ? RED : Pixel::AMARELO, cx, (int)r.width - 16);
        if (in.dano > 0) {
            int previsto = std::max(0, in.dano - chefe->getReducaoPendente());
            textoCentro(TextFormat("DANO %d", previsto), (int)r.y + 52, 20, WHITE, cx);
        }
        Pixel::desenharTextoQuebrado(in.detalhe, (int)r.x + 12, (int)r.y + 76, (int)r.width - 24, 10,
                                     Pixel::CINZA, 12);
    }

    void desenharStatusChefe() const {
        if (estado == Estado::ChefeDerrotado || estado == Estado::Recompensa || estado == Estado::VitoriaFinal) return;
        int sy = 100;
        if (chefe->estaAtordoado()) {
            DrawText("ATORDOADO!", 790, sy, 20, Pixel::AMARELO);
            sy += 26;
        }
        if (chefe->getCorrupcaoTurnos() > 0) {
            DrawText(TextFormat("BIOS CORROMPIDA: -%d x%d", chefe->getCorrupcaoDano(), chefe->getCorrupcaoTurnos()),
                     790, sy, 20, Pixel::ROXO);
            sy += 26;
        }
        if (chefe->getReducaoPendente() > 0) {
            DrawText(TextFormat("PREGUICA: -%d no ataque", chefe->getReducaoPendente()), 790, sy, 20, ORANGE);
        }
    }

    void desenharCaixaDialogo() const {
        Rectangle caixa = {MAO_X, 222, MAO_LARGURA, 66};
        Pixel::desenharPainel(caixa, Pixel::ESCURO, Pixel::BORDA);
        Pixel::desenharTextoQuebrado(mensagem, (int)caixa.x + 18, 234, (int)caixa.width - 40, 20, WHITE, 24);
    }

    void desenharLinhaDeTurno() const {
        DrawText("CAFE", (int)MAO_X, 308, 20, Pixel::BORDA);
        int total = std::max(aluno.getCafe(), CAFE_POR_TURNO);
        for (int i = 0; i < total; i++) {
            Pixel::desenharFigura(Pixel::figuraCafe(), (int)MAO_X + 70 + i * 38, 302, 4,
                                  i < aluno.getCafe() ? BLANK : Color{60, 54, 80, 255});
        }

        if (estado == Estado::TurnoAluno) {
            textoCentro("SUA VEZ!", 308, 20, Pixel::AMARELO);
            desenharBotao(BOTAO_FIM_TURNO, "FIM DE TURNO", RED);
            textoCentro("(ou ESPACO)", 342, 10, Pixel::CINZA, (int)(BOTAO_FIM_TURNO.x + BOTAO_FIM_TURNO.width / 2));
        } else if (estado == Estado::TurnoInimigo) {
            int pontos = (int)(GetTime() * 3) % 4;
            textoCentro(chefe->getNome() + " ESTA AGINDO" + std::string(pontos, '.'), 308, 20, RED);
        }
    }

    void desenharPilha(Rectangle r, size_t quantidade, const char* rotulo, bool virada) const {
        if (quantidade == 0) {
            Pixel::desenharPainel(r, Pixel::FUNDO, Color{60, 54, 80, 255}, 4);
        } else {
            int camadas = (int)std::min<size_t>(quantidade, 3);
            for (int i = camadas - 1; i >= 0; i--) {
                Rectangle c = {r.x + i * 4, r.y - i * 4, r.width, r.height};
                if (virada) Carta::desenharVerso(c);
                else Pixel::desenharPainel(c, Pixel::PAINEL, Pixel::CINZA, 4);
            }
        }
        textoCentro(rotulo, (int)(r.y + r.height + 10), 10, Pixel::CINZA, (int)(r.x + r.width / 2));
        textoCentro(TextFormat("%d", (int)quantidade), (int)(r.y + r.height + 24), 20, Pixel::BORDA,
                    (int)(r.x + r.width / 2));
    }

    void desenharMao() {
        const auto& mao = baralho.getMao();
        for (int i = 0; i < (int)mao.size(); i++) {
            if (i == destaque) continue;
            mao[i]->desenhar(false, aluno.getCafe() >= mao[i]->getCusto());
            if (raioX) desenharRaioXCarta(*mao[i]);
        }
        if (destaque >= 0 && destaque < (int)mao.size()) {
            Carta& c = *mao[destaque];
            Rectangle r = c.getHitbox();
            c.setPosicao(r.x, r.y - SUBIDA_DESTAQUE);
            c.desenhar(true, aluno.getCafe() >= c.getCusto());
            if (raioX) desenharRaioXCarta(c);
            c.setPosicao(r.x, r.y);
        }
    }

    // Etiqueta do Raio-X em cima da carta: classe real + classes-mae
    void desenharRaioXCarta(const Carta& c) const {
        Rectangle r = c.getHitbox();
        DrawRectangle((int)r.x + 6, (int)r.y - 30, (int)r.width - 12, 28, Fade(BLACK, 0.85f));
        DrawRectangleLines((int)r.x + 6, (int)r.y - 30, (int)r.width - 12, 28, Pixel::AMARELO);
        DrawText(nomeDaClasse(typeid(c)).c_str(), (int)r.x + 12, (int)r.y - 27, 10, Pixel::AMARELO);
        DrawText((": " + c.getClasseMae()).c_str(), (int)r.x + 12, (int)r.y - 14, 10, LIGHTGRAY);
    }

    Rectangle retanguloReliquia(int i) const { return {20.0f + i * 34, 76, 30, 30}; }

    void desenharReliquias() const {
        for (int i = 0; i < (int)reliquias.size(); i++) {
            Rectangle r = retanguloReliquia(i);
            Pixel::desenharPainel(r, Pixel::ESCURO, mouseEm(r) ? Pixel::AMARELO : Pixel::CINZA, 2);
            Pixel::desenharFigura(reliquias[i]->getIcone(), (int)r.x + 3, (int)r.y + 3, 3);
        }
    }

    void desenharDicaReliquia() const {
        for (int i = 0; i < (int)reliquias.size(); i++) {
            if (!mouseEm(retanguloReliquia(i))) continue;
            const Reliquia& rel = *reliquias[i];
            Rectangle caixa = {20, 112, 320, raioX ? 74.0f : 60.0f};
            Pixel::desenharPainel(caixa, Pixel::ESCURO, Pixel::AMARELO, 3);
            DrawText(rel.getNome().c_str(), 32, 122, 20, Pixel::AMARELO);
            DrawText(rel.getDescricao().c_str(), 32, 148, 10, WHITE);
            if (raioX) DrawText((nomeDaClasse(typeid(rel)) + " : Reliquia").c_str(), 32, 164, 10, Pixel::CINZA);
        }
    }

    void desenharPainelRaioX() const {
        Rectangle p = PAINEL_RAIO_X;
        Pixel::desenharPainel(p, Color{8, 6, 16, 255}, Pixel::AMARELO, 3);
        int x = (int)p.x + 12, y = (int)p.y + 10;
        DrawText("RAIO-X DA POO  [F1]", x, y, 10, Pixel::AMARELO);
        const Inimigo& c = *chefe;
        DrawText(("aluno: Jogador   chefe: " + nomeDaClasse(typeid(c))).c_str(), x, y + 16, 10, WHITE);
        DrawText("ultimas chamadas virtuais:", x, y + 34, 10, Pixel::CINZA);
        for (size_t k = 0; k < chamadasRaioX.size(); k++) {
            bool ultima = k + 1 == chamadasRaioX.size();
            DrawText(("> " + chamadasRaioX[k]).c_str(), x, y + 50 + (int)k * 14, 10, ultima ? GREEN : LIGHTGRAY);
        }
    }

    void desenharIntroChefe() const {
        DrawRectangle(0, 216, LARGURA_TELA, ALTURA_TELA - 216, Fade(Pixel::FUNDO, 0.88f));
        Rectangle p = {290, 236, 700, 240};
        Pixel::desenharPainel(p, Pixel::PAINEL, chefe->getCorTema(), 6);
        textoCentro(TextFormat("ETAPA %d DE %d", etapa + 1, TOTAL_ETAPAS), 256, 20, Pixel::CINZA);
        textoCentro(chefe->getNome(), 284, 40, chefe->getCorTema());
        Pixel::desenharTextoQuebrado(chefe->getFalaEntrada(), 320, 342, 640, 20, WHITE, 24);
        if (((int)(GetTime() * 2)) % 2 == 0) textoCentro("CLIQUE PARA COMECAR", 432, 20, Pixel::AMARELO);
    }

    void desenharRecompensa() {
        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(Pixel::FUNDO, 0.93f));
        textoCentro(TextFormat("ETAPA %d/%d CONCLUIDA!", etapa + 1, TOTAL_ETAPAS), 30, 40, GREEN);
        textoCentro(curaDoIntervalo > 0 ? TextFormat("Intervalo do cafe: +%d LP", curaDoIntervalo)
                                        : "Intervalo do cafe: seu LP ja esta cheio!",
                    84, 20, Pixel::BORDA);

        if (reliquiaNova) {
            std::string txt = "NOVA RELIQUIA: " + reliquiaNova->getNome() + " - " + reliquiaNova->getDescricao();
            int w = MeasureText(txt.c_str(), 20);
            int x = (LARGURA_TELA - w) / 2 + 20;
            Pixel::desenharFigura(reliquiaNova->getIcone(), x - 40, 112, 4);
            DrawText(txt.c_str(), x, 118, 20, Pixel::AMARELO);
        }

        textoCentro("ESCOLHA 1 CARTA PARA O SEU BARALHO", 176, 20, WHITE);
        posicionarOpcoes();
        for (int k = 0; k < (int)opcoesRecompensa.size(); k++) {
            Carta& c = *opcoesRecompensa[k];
            Rectangle r = c.getHitbox();
            bool emCima = k == destaqueRecompensa;
            if (emCima) c.setPosicao(r.x, r.y - 16);
            c.desenhar(emCima, true);
            if (raioX) desenharRaioXCarta(c);
            c.setPosicao(r.x, r.y);
        }

        desenharBotao(BOTAO_PULAR, "PULAR", Pixel::CINZA);
        textoCentro(TextFormat("Seu baralho: %d cartas", (int)baralho.tamanhoTotal()), 660, 10, Pixel::CINZA);
    }

    void desenharDerrota() const {
        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(Pixel::FUNDO, 0.88f));
        Pixel::desenharPainel({340, 190, 600, 320}, Pixel::PAINEL, RED, 8);
        textoCentro("FIM DE JOGO!", 216, 40, RED);
        textoCentro(chefe->getNome() + TextFormat(" venceu voce na etapa %d/%d.", etapa + 1, TOTAL_ETAPAS), 276,
                    20, Pixel::BORDA, LARGURA_TELA / 2, 570);
        textoCentro(TextFormat("Turnos: %d    Cartas jogadas: %d    Reliquias: %d", totalTurnos, totalCartasJogadas,
                               (int)reliquias.size()),
                    320, 10, Pixel::CINZA);
        textoCentro("Nao desista: escolha cartas melhores e use as reliquias!", 350, 10, Pixel::CINZA);
        desenharBotao(BOTAO_DE_NOVO, "JOGAR DE NOVO", GREEN);
        desenharBotao(BOTAO_MENU, "MENU", Pixel::BORDA);
        textoCentro("ENTER: jogar de novo     ESC: menu", 490, 10, Pixel::CINZA);
    }

    void desenharVitoriaFinal() const {
        DrawRectangle(0, 0, LARGURA_TELA, ALTURA_TELA, Fade(Pixel::FUNDO, 0.82f));
        Pixel::desenharPainel({290, 150, 700, 370}, Pixel::PAINEL, GREEN, 8);
        textoCentro("NOTA 10!", 172, 80, GREEN);
        textoCentro("VOCE VENCEU!", 262, 40, Pixel::AMARELO);
        textoCentro("Voce derrotou os 4 chefes do jogo!", 318, 20, Pixel::BORDA,
                    LARGURA_TELA / 2, 660);
        textoCentro(TextFormat("Turnos: %d    Cartas jogadas: %d    LP final: %d    Reliquias: %d", totalTurnos,
                               totalCartasJogadas, aluno.getLP(), (int)reliquias.size()),
                    360, 10, Pixel::CINZA);
        desenharBotao(BOTAO_DE_NOVO, "JOGAR DE NOVO", GREEN);
        desenharBotao(BOTAO_MENU, "MENU", Pixel::BORDA);
        textoCentro("ENTER: jogar de novo     ESC: menu", 496, 10, Pixel::CINZA);
    }
};

// Icone da janela gerado a partir da figura do Bug (sem arquivo de imagem)
void definirIconeDaJanela() {
    BugDeCompilacao bug;
    const auto& figura = bug.getFigura(0);
    Image icone = GenImageColor(32, 32, BLANK);
    for (size_t linha = 0; linha < figura.size(); linha++) {
        for (size_t col = 0; col < figura[linha].size(); col++) {
            Color cor = Pixel::corDoPixel(figura[linha][col]);
            if (cor.a > 0) ImageDrawRectangle(&icone, (int)col * 2, 4 + (int)linha * 2, 2, 2, cor);
        }
    }
    SetWindowIcon(icone);
    UnloadImage(icone);
}

int main() {
    InitWindow(LARGURA_TELA, ALTURA_TELA, "IFSP Duelo de Cartas");
    definirIconeDaJanela();
    InitAudioDevice();
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);  // ESC volta de tela em vez de fechar o jogo

    {
        Jogo jogo;
        while (!WindowShouldClose() && !jogo.querSair()) {
            jogo.atualizar();
            jogo.desenhar();
        }
    }  // o Jogo (e os sons dele) e destruido ANTES de fechar o audio

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
