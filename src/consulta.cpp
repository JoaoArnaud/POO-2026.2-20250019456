#include "clinica/consulta.hpp"

#include <utility>

namespace clinica {

Consulta::Consulta(std::string data, std::string medico, std::string especialidade,
                   int precoCentavos, bool retorno)
    : Atendimento(std::move(data), std::move(medico)),
      especialidade_(std::move(especialidade)),
      preco_(precoCentavos),
      retorno_(retorno) {
    ++vivos_;
    ++criados_;
}

Consulta::~Consulta() { --vivos_; }

std::string Consulta::descricao() const {
    return "Consulta de " + especialidade_ + (retorno_ ? " (retorno)" : "");
}

int Consulta::valorCentavos() const { return retorno_ ? 0 : preco_; }

int Consulta::vivos() noexcept { return vivos_; }
int Consulta::criados() noexcept { return criados_; }

}  // namespace clinica
