#pragma once

#include <string>

#include "clinica/atendimento.hpp"
#include "clinica/laudavel.hpp"

namespace clinica {

class Exame final : public Atendimento, public Laudavel {
public:
    Exame(std::string data, std::string responsavel, std::string nome,
          int precoCentavos, bool urgente = false);
    ~Exame() override;

    void registrarResultado(std::string resultado);

    std::string descricao() const override;
    int valorCentavos() const override;
    std::string laudo() const override;
    int prazoLaudoDias() const override;

    static int vivos() noexcept;
    static int criados() noexcept;

private:
    std::string nome_;
    int preco_;
    bool urgente_;
    std::string resultado_;

    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};

}  // namespace clinica
