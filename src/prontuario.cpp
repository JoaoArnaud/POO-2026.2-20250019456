#include "clinica/prontuario.hpp"

#include <ostream>
#include <stdexcept>
#include <utility>

namespace clinica {

Prontuario::Prontuario(std::string nomePaciente) : paciente_(std::move(nomePaciente)) {}

Prontuario& Prontuario::operator+=(std::unique_ptr<Atendimento> atendimento) {
    if (!atendimento) {
        throw std::invalid_argument("prontuario nao registra atendimento vazio");
    }
    push_back(std::move(atendimento));
    return *this;
}

const std::string& Prontuario::paciente() const noexcept { return paciente_; }

int Prontuario::totalCentavos() const {
    int total = 0;
    for (const auto& atendimento : *this) {
        total += atendimento->valorCentavos();
    }
    return total;
}

std::ostream& operator<<(std::ostream& saida, const Prontuario& prontuario) {
    saida << "Prontuario de " << prontuario.paciente() << " (" << prontuario.size()
          << " atendimento(s))\n";
    for (const auto& atendimento : prontuario) {
        saida << "    " << *atendimento << '\n';
    }
    return saida << "    total: " << formatarReais(prontuario.totalCentavos());
}

}  // namespace clinica
