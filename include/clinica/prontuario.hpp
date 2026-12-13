#pragma once

#include <iosfwd>
#include <memory>
#include <string>

#include "clinica/atendimento.hpp"
#include "clinica/historico.hpp"

namespace clinica {

class Prontuario final : public Historico<Atendimento> {
public:
    explicit Prontuario(std::string nomePaciente);

    Prontuario& operator+=(std::unique_ptr<Atendimento> atendimento);

    const std::string& paciente() const noexcept;
    int totalCentavos() const;

private:
    std::string paciente_;
};

std::ostream& operator<<(std::ostream& saida, const Prontuario& prontuario);

}  // namespace clinica
