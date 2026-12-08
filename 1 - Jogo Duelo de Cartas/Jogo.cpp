// =========================================================
// Jogo.cpp: o que cada tela faz (atualizar) e como ela
// aparece (desenhar). As declaracoes estao em Jogo.h.
// =========================================================
#include "Jogo.h"

#include <algorithm>
#include <cmath>
#include <typeinfo>

#include "Pixel.h"
#include "RaioX.h"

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

// ---------------------------------------------------------
// Pequenos utilitarios de interface
// ---------------------------------------------------------
// Escreve um texto centralizado (diminui a fonte se nao couber).
void textoCentro(const std::string& texto, int y, int fonte, Color cor, int centroX = LARGURA_TELA / 2,
                 int larguraMax = LARGURA_TELA - 40) {
    fonte = Pixel::fonteQueCabe(texto, fonte, larguraMax);
    DrawText(texto.c_str(), centroX - MeasureText(texto.c_str(), fonte) / 2, y, fonte, cor);
}

// Verdadeiro se o mouse esta em cima do retangulo.
bool mouseEm(Rectangle r) { return CheckCollisionPointRec(GetMousePosition(), r); }

// Verdadeiro se clicou com o botao esquerdo dentro do retangulo.
bool clicouEm(Rectangle r) { return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && mouseEm(r); }

// Desenha um botao (fica amarelo com o mouse em cima).
void desenharBotao(Rectangle r, const char* texto, Color borda) {
    bool emCima = mouseEm(r);
    Pixel::desenharPainel(r, emCima ? Color{70, 60, 100, 255} : Pixel::PAINEL, emCima ? Pixel::AMARELO : borda, 4);
    textoCentro(texto, (int)(r.y + r.height / 2 - 10), 20, WHITE, (int)(r.x + r.width / 2));
}

// Construtor: sorteia a posicao das 110 estrelas do fundo.
Jogo::Jogo() {
    for (int i = 0; i < 110; i++) {
        estrelas.push_back({(float)GetRandomValue(0, LARGURA_TELA / 4) * 4,
                            (float)GetRandomValue(0, ALTURA_TELA / 4) * 4});
    }
}

// Verdadeiro quando o jogador clicou em SAIR (o main fecha o jogo).
bool Jogo::querSair() const { return sair; }

// ===================================================== ATUALIZACAO
// Roda 60 vezes por segundo: le o mouse e o teclado e aplica as regras.
// O switch faz uma coisa diferente para cada tela (Estado).
void Jogo::atualizar() {
    // dt = quanto tempo passou desde o ultimo quadro (em segundos)
    float dt = GetFrameTime();
    efeitos.atualizar(dt);
    if (cronometroDanoChefe > 0) cronometroDanoChefe -= dt;

    // Teclas que valem em qualquer tela: F1 liga o Raio-X e M tira o som
    if (IsKeyPressed(KEY_F1)) {
        raioX = !raioX;
        sons.tocar(Sons::Clique);
    }
    if (IsKeyPressed(KEY_M)) sons.alternarMudo();

    // Cada tela (Estado) tem as suas regras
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

        // Espera um pouco (cronometro) para o jogador ver, e entao o chefe age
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
// Roda 60 vezes por segundo, depois do atualizar(): apaga a tela e desenha tudo de novo.
void Jogo::desenhar() {
    // Tudo que e desenhado fica entre BeginDrawing() e EndDrawing()
    BeginDrawing();
    // Apaga o quadro anterior pintando o fundo
    ClearBackground(Pixel::FUNDO);
    if (estado == Estado::Titulo) desenharTitulo();
    else if (estado == Estado::ComoJogar) desenharComoJogar();
    else desenharLuta();
    EndDrawing();
}

// ===================================================== FLUXO DA PARTIDA
// Comeca uma partida do zero: vida cheia, baralho inicial, sem reliquias, etapa 1.
void Jogo::novaPartida() {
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

// Prepara a luta da etapa atual: cria o chefe, arruma o baralho e mostra a fala do chefe.
void Jogo::iniciarEtapa() {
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

// Comeca a luta (depois da fala do chefe): ativa as reliquias de comeco de luta.
void Jogo::comecarLuta() {
    linhaReliquia = 0;
    // Cada reliquia age (polimorfismo: cada uma tem o seu aoIniciarLuta)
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

// Comeco do turno do aluno: recebe 3 cafes (menos os roubados), compra ate 5
// cartas, as reliquias agem e o chefe planeja o proximo ataque.
void Jogo::iniciarTurnoAluno() {
    turno++;
    totalTurnos++;

    // 1) Cafe do turno: 3, menos os cafes roubados pelo Vazamento de Memoria
    int bloqueado = aluno.consumirCafeBloqueado();
    aluno.definirCafe(std::max(0, CAFE_POR_TURNO - bloqueado));
    if (bloqueado > 0) efeitos.texto(TextFormat("-%d CAFE (vazamento!)", bloqueado), {130, 270}, Pixel::CAFE);

    // 2) Compra cartas ate ficar com 5 na mao
    baralho.comprarAte(TAMANHO_MAO);

    // 3) Cada reliquia age (polimorfismo: cada uma tem o seu aoIniciarTurno)
    for (auto& r : reliquias) {
        Reliquia& rel = *r;
        std::string msg = rel.aoIniciarTurno(aluno, turno);  // POLIMORFISMO (reliquia)
        if (!msg.empty()) {
            registrarRaioX(nomeDaClasse(typeid(rel)) + "::aoIniciarTurno()");
            textoReliquia(msg);
        }
    }
    // Compra as cartas extras que as reliquias pediram
    baralho.comprar(aluno.consumirComprasPendentes());
    linhaReliquia = 0;

    // 4) O chefe planeja o ataque (aparece na caixa PROXIMA ACAO)
    Inimigo& c = *chefe;
    std::string evento = c.iniciarTurno();  // POLIMORFISMO (chefe planeja)
    registrarRaioX(nomeDaClasse(typeid(c)) + "::planejar()");
    // Evento especial (Prova Final entrando na fase 2): som, tremor e explosao
    if (!evento.empty()) {
        mensagem = evento;
        sons.tocar(Sons::Fase2);
        efeitos.tremer(12);
        efeitos.explosao(CENTRO_CHEFE, ORANGE, 50, 400);
    }
    estado = Estado::TurnoAluno;
}

// Turno do aluno: ve qual carta esta embaixo do mouse e trata os cliques
// (jogar carta, FIM DE TURNO ou ESPACO, e F9 para vencer o chefe na demonstracao).
void Jogo::atualizarTurnoAluno() {
    // Arruma as cartas na tela e ve qual esta embaixo do mouse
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

    // Clicou numa carta = joga a carta.
    // Clicou em FIM DE TURNO (ou apertou ESPACO) = passa a vez para o chefe.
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

// Joga a carta clicada: paga o cafe, aplica o efeito (polimorfismo), manda a
// carta para o descarte e dispara as animacoes e os sons.
void Jogo::jogarCarta(int indice) {
    // Referencia para a CLASSE BASE: pode ser qualquer uma das 17 cartas
    Carta& carta = *baralho.getMao()[indice];
    // 1) Paga o custo. Sem cafe suficiente: mensagem de erro, som e um tremor pequeno
    if (!aluno.gastarCafe(carta.getCusto())) {
        mensagem = TextFormat("Cafe insuficiente! '%s' custa %d cafe(s). Clique em FIM DE TURNO.",
                         carta.getNome().c_str(), carta.getCusto());
        sons.tocar(Sons::Erro);
        efeitos.tremer(3);
        return;
    }

    // 2) Guarda os numeros de antes e copia os dados da carta para a animacao
    // (copia porque a carta vai sair da mao)
    Retrato antes = tirarRetrato();
    Rectangle origem = carta.getHitbox();
    origem.y -= SUBIDA_DESTAQUE;
    std::vector<std::string> icone = carta.getIcone();
    Color cor = carta.getCorTema();
    bool maldicao = carta.ehMaldicao();

    // >>> CHAMADA POLIMORFICA: cada carta executa o SEU efeito <<<
    mensagem = carta.aplicarEfeito(aluno, *chefe);
    // Anota a chamada no painel do Raio-X (typeid descobre a classe real)
    registrarRaioX(nomeDaClasse(typeid(carta)) + "::aplicarEfeito()");
    totalCartasJogadas++;

    // 3) A carta vai para o descarte (ou some, se for Aviso) e compra as cartas pedidas
    if (maldicao) baralho.exaurirDaMao(indice);  // Aviso some de vez
    else baralho.descartarDaMao(indice);
    destaque = -1;
    baralho.comprar(aluno.consumirComprasPendentes());

    // 4) A carta voa ate o chefe se mexeu nele; senao voa ate o aluno (cura, escudo...)
    bool afetouChefe = chefe->getLP() != antes.lpChefe || chefe->estaAtordoado() != antes.atordoado ||
                       chefe->getCorrupcaoTurnos() != antes.corrupcao ||
                       chefe->getReducaoPendente() != antes.preguica;
    efeitos.cartaVoando(icone, cor, origem, afetouChefe ? CENTRO_CHEFE : CENTRO_ALUNO);
    sons.tocar(Sons::JogarCarta);
    // 5) Numeros, particulas, tremor e sons de acordo com o que mudou
    reagir(antes, cor);

    // 6) Alguem morreu?
    if (!chefe->estaVivo()) chefeDerrotado();
    else if (!aluno.estaVivo()) derrota();
}

// Turno do chefe: ele age e depois o jogo ve se alguem morreu.
void Jogo::executarTurnoChefe() {
    Retrato antes = tirarRetrato();
    Inimigo& c = *chefe;
    // O chefe age (polimorfismo: cada chefe ataca do seu jeito)
    mensagem = c.jogarTurno(aluno, baralho);
    if (antes.atordoado) registrarRaioX("Inimigo::jogarTurno() -> atordoado!");
    else if (c.estaVivo()) registrarRaioX(nomeDaClasse(typeid(c)) + "::executarAcao()");
    // Mesma reacao das cartas: mostra o dano, treme a tela, pisca vermelho...
    reagir(antes, Pixel::ROXO);

    // Se ninguem morreu, volta a vez do aluno
    if (!c.estaVivo()) chefeDerrotado();
    else if (!aluno.estaVivo()) derrota();
    else iniciarTurnoAluno();
}

// Chefe com vida 0: comeca a animacao de morte (explosao, tremor e som).
void Jogo::chefeDerrotado() {
    estado = Estado::ChefeDerrotado;
    cronometro = DURACAO_MORTE_CHEFE;
    destaque = -1;
    mensagem = chefe->getNome() + " foi derrotado!";
    efeitos.explosao(CENTRO_CHEFE, chefe->getCorTema(), 90, 520);
    efeitos.tremer(14);
    sons.tocar(Sons::ChefeDerrotado);
}

// Aluno com vida 0: vai para a tela de derrota.
void Jogo::derrota() {
    estado = Estado::Derrota;
    destaque = -1;
    efeitos.tremer(16);
    sons.tocar(Sons::Derrota);
}

// Depois de vencer um chefe: cura o aluno, da uma reliquia nova e sorteia
// 3 cartas para a recompensa. Se era o ultimo chefe, mostra a vitoria.
void Jogo::fimDaEtapa() {
    // Era o ultimo chefe: vitoria!
    if (etapa == TOTAL_ETAPAS - 1) {
        estado = Estado::VitoriaFinal;
        sons.tocar(Sons::VitoriaFinal);
        efeitos.confete(150);
        return;
    }

    // "Intervalo do cafe": cura 600 de vida
    curaDoIntervalo = aluno.alterarLP(CURA_ENTRE_ETAPAS);

    // Sorteia uma reliquia que o aluno ainda nao tem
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

// Tela de recompensa: clicar numa carta coloca ela no baralho; PULAR nao pega nenhuma.
void Jogo::atualizarRecompensa() {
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
        // A carta escolhida vai para o baralho (std::move: o unique_ptr muda de dono)
        baralho.adicionarNaCompra(std::move(opcoesRecompensa[destaqueRecompensa]));
        proximaEtapa();
    } else if (mouseEm(BOTAO_PULAR)) {
        sons.tocar(Sons::Clique);
        proximaEtapa();
    }
}

// Passa para o proximo chefe.
void Jogo::proximaEtapa() {
    opcoesRecompensa.clear();
    etapa++;
    iniciarEtapa();
}

// ===================================================== REACOES (efeitos + sons)
// Tira uma "foto" dos numeros (vida, escudo, efeitos) antes de uma acao.
Retrato Jogo::tirarRetrato() const {
    return {aluno.getLP(), chefe->getLP(), aluno.getEscudo(), chefe->getReducaoPendente(),
            chefe->getCorrupcaoTurnos(), chefe->estaAtordoado()};
}

// Compara a foto de antes com o estado de agora e dispara os efeitos certos:
// numero de dano, particulas, tremor de tela, clarao vermelho e sons.
void Jogo::reagir(const Retrato& antes, Color corDoGolpe) {
    // Diferenca entre agora e antes (negativo = perdeu, positivo = ganhou)
    int dChefe = chefe->getLP() - antes.lpChefe;
    int dAluno = aluno.getLP() - antes.lpAluno;
    int dEscudo = aluno.getEscudo() - antes.escudo;

    // Chefe levou dano: numero vermelho, explosao, tremor e o chefe pisca branco
    if (dChefe < 0) {
        efeitos.texto(TextFormat("%d", dChefe), {CENTRO_CHEFE.x + GetRandomValue(-40, 40), 110}, RED);
        efeitos.explosao(CENTRO_CHEFE, corDoGolpe, 12 + std::min(30, -dChefe / 20));
        efeitos.tremer(-dChefe >= 400 ? 8 : 4);
        cronometroDanoChefe = 0.35f;
        sons.tocar(Sons::DanoChefe);
    }
    // Aluno levou dano: tremor forte, clarao vermelho e som grave
    if (dAluno < 0) {
        efeitos.texto(TextFormat("%d LP", dAluno), {60, 140}, RED);
        efeitos.tremer(10);
        efeitos.piscarVermelho(0.3f);
        sons.tocar(Sons::DanoAluno);
    } else if (dAluno > 0) {
        // Aluno curou: numero verde e brilho subindo
        efeitos.texto(TextFormat("+%d LP", dAluno), {60, 140}, GREEN);
        efeitos.brilhoSubindo({20, 30, 400, 30}, GREEN, 25);
        sons.tocar(Sons::Cura);
    }
    // Ganhou escudo: numero azul e brilho azul
    if (dEscudo > 0) {
        efeitos.texto(TextFormat("+%d ESCUDO", dEscudo), {60, 170}, Pixel::AZUL);
        efeitos.brilhoSubindo({20, 30, 400, 30}, Pixel::AZUL, 25);
        sons.tocar(Sons::Escudo);
    }
    // Efeitos novos no chefe: atordoado, BIOS corrompida ou preguica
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

// Mostra o texto de uma reliquia na tela (um embaixo do outro).
void Jogo::textoReliquia(const std::string& msg) {
    efeitos.texto(msg, {900, 170.0f + 26 * linhaReliquia++}, Pixel::AMARELO);
}

// Guarda as 3 ultimas chamadas de metodos virtuais para o painel do Raio-X.
void Jogo::registrarRaioX(const std::string& chamada) {
    chamadasRaioX.push_back(chamada);
    if (chamadasRaioX.size() > 3) chamadasRaioX.erase(chamadasRaioX.begin());
}

// ===================================================== MAO
// Calcula a posicao de cada carta da mao para elas ficarem centralizadas.
void Jogo::organizarMao() {
    const auto& mao = baralho.getMao();
    size_t n = mao.size();
    if (n == 0) return;
    // Distancia entre as cartas: se forem muitas, elas se sobrepoem para caber
    float passo = n > 1 ? std::min(Carta::LARGURA + 12, (MAO_LARGURA - Carta::LARGURA) / (n - 1)) : 0;
    float larguraTotal = Carta::LARGURA + passo * (n - 1);
    float x0 = MAO_X + (MAO_LARGURA - larguraTotal) / 2;
    for (size_t i = 0; i < n; i++) mao[i]->setPosicao(x0 + passo * i, MAO_Y);
}

// Descobre qual carta da mao esta embaixo do mouse (-1 = nenhuma).
// O laco vai de tras pra frente porque a carta de cima tem prioridade.
int Jogo::cartaSobMouse() const {
    const auto& mao = baralho.getMao();
    for (int i = (int)mao.size() - 1; i >= 0; i--) {
        Rectangle r = mao[i]->getHitbox();
        if (i == destaque) { r.y -= SUBIDA_DESTAQUE; r.height += SUBIDA_DESTAQUE; }
        if (mouseEm(r)) return i;
    }
    return -1;
}

// Posiciona as 3 cartas da tela de recompensa.
void Jogo::posicionarOpcoes() {
    for (size_t k = 0; k < opcoesRecompensa.size(); k++) {
        opcoesRecompensa[k]->setPosicao(300 + k * 240.0f, 236);
    }
}

// ===================================================== TELAS
// Desenha o ceu estrelado do fundo (algumas estrelas piscam).
void Jogo::desenharEstrelas() const {
    for (size_t i = 0; i < estrelas.size(); i++) {
        bool brilha = ((int)(GetTime() * 2) + (int)i) % 9 == 0;
        DrawRectangle((int)estrelas[i].x, (int)estrelas[i].y, brilha ? 4 : 2, brilha ? 4 : 2,
                      brilha ? Pixel::BORDA : Color{70, 64, 96, 255});
    }
}

// Tela de titulo: nome do jogo, o Bug animado e os botoes.
void Jogo::desenharTitulo() {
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

// Tela de instrucoes (como jogar).
void Jogo::desenharComoJogar() {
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

// Desenha a tela da luta. Tudo que treme fica entre BeginMode2D e EndMode2D,
// com uma Camera2D que se mexe um pouco por causa do tremor.
void Jogo::desenharLuta() {
    if (estado != Estado::TurnoAluno) organizarMao();

    // Camera 2D que se mexe um pouco a cada quadro = tela tremendo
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

    // Fora da camera (nao tremem): clarao vermelho, Raio-X e as telas por cima da luta
    efeitos.desenharClarao();
    if (raioX) desenharPainelRaioX();

    switch (estado) {
        case Estado::IntroChefe: desenharIntroChefe(); break;
        case Estado::Recompensa: desenharRecompensa(); break;
        case Estado::Derrota: desenharDerrota(); break;
        case Estado::VitoriaFinal: desenharVitoriaFinal(); break;
        default: break;
    }

    // Particulas e textos por ultimo, para ficarem na frente de tudo
    efeitos.desenhar();
    desenharDicaReliquia();
}

// Barra de cima: vida do aluno, etapa e turno, e vida do chefe.
void Jogo::desenharHeader() const {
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

// Desenha o chefe animado e os sinais dos efeitos nele (BIOS roxa, estrelinhas, Zzz).
void Jogo::desenharChefe() const {
    const int escala = 10, largura = 16 * escala;
    int x = (LARGURA_TELA - largura) / 2;
    int y = 80;
    double t = GetTime();

    // Levou dano agora ha pouco: fica branco e treme um pouco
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
        // Animacao: a cada 0,4 s troca o quadro do desenho (0, 1, 0, 1...)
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

// Caixa PROXIMA ACAO: mostra o que o chefe vai fazer no turno dele.
void Jogo::desenharIntencao() const {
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

// Lista os efeitos ativos no chefe (atordoado, BIOS corrompida e preguica).
void Jogo::desenharStatusChefe() const {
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

// Caixa de mensagens no meio da tela (o que acabou de acontecer).
void Jogo::desenharCaixaDialogo() const {
    Rectangle caixa = {MAO_X, 222, MAO_LARGURA, 66};
    Pixel::desenharPainel(caixa, Pixel::ESCURO, Pixel::BORDA);
    Pixel::desenharTextoQuebrado(mensagem, (int)caixa.x + 18, 234, (int)caixa.width - 40, 20, WHITE, 24);
}

// Linha do meio: xicaras de cafe, de quem e a vez e o botao FIM DE TURNO.
void Jogo::desenharLinhaDeTurno() const {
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

// Desenha uma pilha de cartas (compra ou descarte) com a quantidade embaixo.
void Jogo::desenharPilha(Rectangle r, size_t quantidade, const char* rotulo, bool virada) const {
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

// Desenha as cartas da mao; a carta com o mouse em cima sobe e e desenhada por ultimo.
void Jogo::desenharMao() {
    const auto& mao = baralho.getMao();
    for (int i = 0; i < (int)mao.size(); i++) {
        if (i == destaque) continue;
        mao[i]->desenhar(false, aluno.getCafe() >= mao[i]->getCusto());
        if (raioX) desenharRaioXCarta(*mao[i]);
    }
    // A carta destacada sobe um pouco e e desenhada por ultimo (fica na frente)
    if (destaque >= 0 && destaque < (int)mao.size()) {
        Carta& c = *mao[destaque];
        Rectangle r = c.getHitbox();
        c.setPosicao(r.x, r.y - SUBIDA_DESTAQUE);
        c.desenhar(true, aluno.getCafe() >= c.getCusto());
        if (raioX) desenharRaioXCarta(c);
        c.setPosicao(r.x, r.y);
    }
}

// Raio-X: etiqueta em cima da carta com a classe real e as classes mae.
void Jogo::desenharRaioXCarta(const Carta& c) const {
    Rectangle r = c.getHitbox();
    DrawRectangle((int)r.x + 6, (int)r.y - 30, (int)r.width - 12, 28, Fade(BLACK, 0.85f));
    DrawRectangleLines((int)r.x + 6, (int)r.y - 30, (int)r.width - 12, 28, Pixel::AMARELO);
    DrawText(nomeDaClasse(typeid(c)).c_str(), (int)r.x + 12, (int)r.y - 27, 10, Pixel::AMARELO);
    DrawText((": " + c.getClasseMae()).c_str(), (int)r.x + 12, (int)r.y - 14, 10, LIGHTGRAY);
}

// Posicao do icone da reliquia numero i (canto de cima, a esquerda).
Rectangle Jogo::retanguloReliquia(int i) const { return {20.0f + i * 34, 76, 30, 30}; }

// Desenha os icones das reliquias que o aluno ja ganhou.
void Jogo::desenharReliquias() const {
    for (int i = 0; i < (int)reliquias.size(); i++) {
        Rectangle r = retanguloReliquia(i);
        Pixel::desenharPainel(r, Pixel::ESCURO, mouseEm(r) ? Pixel::AMARELO : Pixel::CINZA, 2);
        Pixel::desenharFigura(reliquias[i]->getIcone(), (int)r.x + 3, (int)r.y + 3, 3);
    }
}

// Com o mouse em cima de uma reliquia, mostra o nome e o efeito dela.
void Jogo::desenharDicaReliquia() const {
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

// Painel do Raio-X (F1): classes reais do aluno e do chefe e as ultimas chamadas virtuais.
void Jogo::desenharPainelRaioX() const {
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

// Tela de apresentacao do chefe (nome e fala) antes da luta.
void Jogo::desenharIntroChefe() const {
    DrawRectangle(0, 216, LARGURA_TELA, ALTURA_TELA - 216, Fade(Pixel::FUNDO, 0.88f));
    Rectangle p = {290, 236, 700, 240};
    Pixel::desenharPainel(p, Pixel::PAINEL, chefe->getCorTema(), 6);
    textoCentro(TextFormat("ETAPA %d DE %d", etapa + 1, TOTAL_ETAPAS), 256, 20, Pixel::CINZA);
    textoCentro(chefe->getNome(), 284, 40, chefe->getCorTema());
    Pixel::desenharTextoQuebrado(chefe->getFalaEntrada(), 320, 342, 640, 20, WHITE, 24);
    if (((int)(GetTime() * 2)) % 2 == 0) textoCentro("CLIQUE PARA COMECAR", 432, 20, Pixel::AMARELO);
}

// Tela depois de vencer um chefe: cura, reliquia nova e 3 cartas para escolher.
void Jogo::desenharRecompensa() {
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

// Tela de derrota, com os numeros da partida.
void Jogo::desenharDerrota() const {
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

// Tela de vitoria final, com confete e os numeros da partida.
void Jogo::desenharVitoriaFinal() const {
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
