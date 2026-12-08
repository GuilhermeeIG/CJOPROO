# IFSP Duelo de Cartas

Jogo de cartas por turnos em **C++23 + Raylib 5.5**, visual **2D em pixel-art** desenhado só com código
(nenhuma imagem nem áudio externo), feito para mostrar os 4 pilares da Programação Orientada a Objetos.

## Como rodar

### Qt Creator
1. **Arquivo > Abrir arquivo ou projeto...** → escolha o `CMakeLists.txt` desta pasta.
2. Deixe marcado o kit **Desktop MinGW (Raylib)** e clique em **Configure Project**.
3. **Ctrl+R** compila e abre o jogo. **F5** roda com o depurador (dá para pôr um ponto de parada em `aplicarEfeito()`).

### Sem programa nenhum
- Dois cliques em **`jogar.bat`** → compila e abre o jogo.
- No terminal (PowerShell): `.\build.bat` (com o `.\` na frente).

### VS Code
- **Ctrl+Shift+B** compila e abre o jogo.

## Os arquivos

Cada parte do jogo tem dois arquivos: o **`.h`** (cabeçalho) com a declaração da classe
— atributos e a lista de métodos — e o **`.cpp`** com a implementação de cada método
(`int Jogador::alterarLP(int valor) { ... }`). Quem usa a classe só faz `#include` do `.h`.

| Arquivo | Pilar | O que tem |
|---|---|---|
| `Jogador.h` / `.cpp` | **Encapsulamento** | Vida, escudo, café e efeitos são `private`. Só mudam por métodos (`alterarLP`, `receberAtaque`, `atordoar`...) |
| `Carta.h` / `.cpp` | **Abstração** | Classe abstrata `Carta`: métodos virtuais puros `aplicarEfeito()` e `getIcone()` |
| `Professores.h` / `.cpp` | **Herança** | `ProfManzano`, `ProfAvelino`, `ProfJosivan`, `ProfPaulo` herdam de `Carta` |
| `Cartas.h` / `.cpp` | **Polimorfismo** | 12 cartas comuns + 4 lendárias + `Aviso`, cada uma com o seu `override` |
| `Inimigos.h` / `.cpp` | **Herança + Polimorfismo** | `Inimigo : Jogador` e os 4 chefes, cada um com seu `planejar()` e `executarAcao()` |
| `Reliquias.h` / `.cpp` | **Polimorfismo** | Itens passivos com métodos virtuais (`aoIniciarLuta`, `aoIniciarTurno`) |
| `Baralho.h` / `.cpp` | Encapsulamento | Compra → mão → descarte, com `unique_ptr` e `std::move` |
| `Efeitos.h` / `.cpp` | (visual) | Partículas, números que sobem, carta voando, tremor de tela |
| `Sons.h` / `.cpp` | (som) | Sons 8-bit gerados no próprio código |
| `RaioX.h` / `.cpp` | (apresentação) | Descobre a classe real de um objeto enquanto o jogo roda |
| `Jogo.h` / `.cpp` | Coleção polimórfica | Classe `Jogo` com as telas e as regras do turno |
| `Pixel.h` / `.cpp` | (visual) | Cores e funções de desenho em pixel-art |
| `main.cpp` | — | Função `main()`: abre a janela e roda o laço principal |

Hierarquias:
- `Carta` → `ProfManzano` → `FuriaDo1Porcento`
- `Jogador` → `Inimigo` → `FalhaDeSegmentacao`
- `Reliquia` → `GarrafaDeCafe`

## Teclas

| Tecla | O que faz |
|---|---|
| Mouse | Jogar cartas e apertar botões |
| ESPAÇO | Fim de turno |
| **F1** | **Raio-X da POO**: mostra a classe real de cada carta e chefe e as últimas chamadas virtuais |
| M | Liga/desliga o som |
| F9 | Modo demonstração: vence o chefe atual na hora |
| ESC | Volta ao menu |

## Regras

- São **4 chefes** em sequência. A vida do aluno (2000) **continua** de uma luta para a outra.
- Todo turno: **3 cafés** e compra até ter **5 cartas**. Cada carta custa café. Jogue e clique em **FIM DE TURNO**.
- A caixa **PRÓXIMA AÇÃO** mostra o que o chefe vai fazer.
- Venceu um chefe: **+600 de vida**, uma **relíquia** e você **escolhe 1 de 3 cartas** (pode vir lendária).

| Chefe | Vida | O que faz |
|---|---|---|
| Bug de Compilação | 1400 | Ataque cresce +50 por turno; a cada 3 turnos põe um **Aviso** no seu descarte |
| Falha de Segmentação | 1800 | Bate 380, mas às vezes **trava** e perde a vez; a cada 4 turnos destrói seu escudo |
| Vazamento de Memória | 2000 | Alterna **vazamento** (rouba 1 café do próximo turno) e ataque que cresce a cada vazamento |
| A Prova Final | 2800 | Fase 1: a "pegadinha" põe 2 Avisos no baralho. **Fase 2 (metade da vida): TEMPO ACABANDO**, ataque +50 por turno |

A lista completa das cartas está em `CARTAS.txt`.

## Relatório e capturas de tela

Ficam na outra pasta do repositório, [`2 - Projeto Final Qt Creator`](../2%20-%20Projeto%20Final%20Qt%20Creator/):
o relatório em PDF (normas da ABNT), as capturas de tela e a fonte do relatório.

## Autor

Luiz Guilherme dos Santos (CJ302492X) – Curso Superior de Tecnologia em Análise e Desenvolvimento de Sistemas,
IFSP Câmpus Campos do Jordão. Disciplina de Programação Orientada a Objetos, Prof. Paulo.

A pasta `raylib/` contém a biblioteca [Raylib 5.5](https://www.raylib.com/) (licença zlib/libpng), distribuída aqui
apenas para facilitar a compilação.

## Compilar na mão (g++ / MinGW)

```bat
g++ *.cpp -o DueloDeCartas.exe -std=c++23 -O2 -Wall -Wextra -Iraylib/include -Lraylib/lib -lraylib -lopengl32 -lgdi32 -lwinmm -static -static-libgcc -static-libstdc++ -mwindows
```

O `.exe` gerado roda em outro PC sem instalar nada.
