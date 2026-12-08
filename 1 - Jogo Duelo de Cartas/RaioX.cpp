// =========================================================
// RaioX.cpp: descobre o nome da classe real de um objeto (typeid).
// =========================================================
#include "RaioX.h"

#include <cstdlib>

#if defined(__GNUG__)
#include <cxxabi.h>
#endif

// =========================================================
// RAIO-X DA POO
// typeid(objeto) descobre, em TEMPO DE EXECUCAO, a classe real
// de um objeto acessado por ponteiro/referencia da classe base.
// Ex.: um Carta& que na verdade e um FuriaDo1Porcento.
// O GCC devolve o nome "embaralhado" (ex.: 16FuriaDo1Porcento),
// entao usamos __cxa_demangle para deixar legivel.
// =========================================================
std::string nomeDaClasse(const std::type_info& tipo) {
#if defined(__GNUG__)
    int status = 0;
    char* legivel = abi::__cxa_demangle(tipo.name(), nullptr, nullptr, &status);
    std::string resultado = (status == 0 && legivel) ? legivel : tipo.name();
    std::free(legivel);
    return resultado;
#else
    return tipo.name();
#endif
}
