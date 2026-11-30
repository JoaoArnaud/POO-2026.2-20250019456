#pragma once

#include <iosfwd>
#include <memory>
#include <string>
#include <vector>

#include "clinica/atendimento.hpp"

namespace clinica {

class Prontuario final : private std::vector<std::unique_ptr<Atendimento>> {
    using Registros = std::vector<std::unique_ptr<Atendimento>>;

public:
    explicit Prontuario(std::string nomePaciente);

    using Registros::const_iterator;
    using Registros::size;
    using Registros::empty;
    using Registros::cbegin;
    using Registros::cend;

    const_iterator begin() const noexcept { return cbegin(); }
    const_iterator end() const noexcept { return cend(); }

    Prontuario& operator+=(std::unique_ptr<Atendimento> atendimento);

    const std::string& paciente() const noexcept;
    int totalCentavos() const;

private:
    std::string paciente_;
};

std::ostream& operator<<(std::ostream& saida, const Prontuario& prontuario);

}  // namespace clinica
