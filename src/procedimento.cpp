#include "clinica/procedimento.hpp"

#include <utility>

namespace clinica {

Procedimento::Procedimento(std::string data, std::string responsavel, std::string nome,
                           int honorarioCentavos, int materialCentavos)
    : Atendimento(std::move(data), std::move(responsavel)),
      nome_(std::move(nome)),
      honorario_(honorarioCentavos),
      material_(materialCentavos) {
    ++vivos_;
    ++criados_;
}

Procedimento::~Procedimento() { --vivos_; }

std::string Procedimento::descricao() const {
    return "Procedimento " + nome_ + " (material " + formatarReais(material_) + ")";
}

int Procedimento::valorCentavos() const { return honorario_ + material_; }

int Procedimento::vivos() noexcept { return vivos_; }
int Procedimento::criados() noexcept { return criados_; }

}  // namespace clinica
