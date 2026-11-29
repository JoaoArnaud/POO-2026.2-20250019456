#pragma once

#include <string>

#include "clinica/atendimento.hpp"

namespace clinica {

class Consulta final : public Atendimento {
public:
    Consulta(std::string data, std::string medico, std::string especialidade,
             int precoCentavos, bool retorno = false);
    ~Consulta() override;

    std::string descricao() const override;
    int valorCentavos() const override;

    static int vivos() noexcept;
    static int criados() noexcept;

private:
    std::string especialidade_;
    int preco_;
    bool retorno_;

    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};

}  // namespace clinica
