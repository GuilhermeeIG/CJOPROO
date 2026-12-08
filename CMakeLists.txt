cmake_minimum_required(VERSION 3.16)
project(DueloDeCartas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Os .hpp aparecem na arvore do projeto no Qt Creator
add_executable(DueloDeCartas
    main.cpp
    Jogador.hpp
    Carta.hpp
    Professores.hpp
    Pixel.hpp
    Baralho.hpp
    Cartas.hpp
    Inimigos.hpp
    Reliquias.hpp
    Efeitos.hpp
    Sons.hpp
    RaioX.hpp
)

target_compile_options(DueloDeCartas PRIVATE -Wall -Wextra)

# Raylib pre-compilada que esta na pasta ./raylib do projeto
target_include_directories(DueloDeCartas PRIVATE ${CMAKE_SOURCE_DIR}/raylib/include)
target_link_libraries(DueloDeCartas PRIVATE
    ${CMAKE_SOURCE_DIR}/raylib/lib/libraylib.a
    opengl32 gdi32 winmm
)

# Executavel independente (nao precisa de DLLs do MinGW para rodar)
target_link_options(DueloDeCartas PRIVATE -static -static-libgcc -static-libstdc++)
