#pragma once

#include <string>

#include "clinica/atendimento.hpp"

namespace clinica {

class Procedimento final : public Atendimento {
public:
    Procedimento(std::string data, std::string responsavel, std::string nome,
                 int honorarioCentavos, int materialCentavos);
    ~Procedimento() override;

    std::string descricao() const override;
    int valorCentavos() const override;

    static int vivos() noexcept;
    static int criados() noexcept;

private:
    std::string nome_;
    int honorario_;
    int material_;

    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};

}  // namespace clinica
