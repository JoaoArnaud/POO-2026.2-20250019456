#include "clinica/atendimento.hpp"

#include <cstddef>
#include <ostream>
#include <utility>

namespace clinica {

Atendimento::Atendimento(std::string data, std::string responsavel)
    : data_(std::move(data)), responsavel_(std::move(responsavel)) {}

std::string Atendimento::resumo() const {
    return data_ + " | " + descricao() + " | " + responsavel_ + " | " +
           formatarReais(valorCentavos());
}

std::ostream& operator<<(std::ostream& saida, const Atendimento& atendimento) {
    return saida << atendimento.resumo();
}

std::string formatarReais(int centavos) {
    const int reais = centavos / 100;
    const int resto = centavos % 100;

    std::string inteiro = std::to_string(reais);
    for (std::size_t pos = inteiro.size(); pos > 3; pos -= 3) {
        inteiro.insert(pos - 3, ".");
    }
    return "R$ " + inteiro + (resto < 10 ? ",0" : ",") + std::to_string(resto);
}

}  // namespace clinica
