#include "clinica/exame.hpp"

#include <utility>

#include "clinica/erros.hpp"

namespace clinica {

Exame::Exame(std::string data, std::string responsavel, std::string nome,
             int precoCentavos, bool urgente)
    : Atendimento(std::move(data), std::move(responsavel)),
      nome_(std::move(nome)),
      preco_(precoCentavos),
      urgente_(urgente) {
    ++vivos_;
    ++criados_;
}

Exame::~Exame() { --vivos_; }

void Exame::registrarResultado(std::string resultado) { resultado_ = std::move(resultado); }

std::string Exame::descricao() const {
    return "Exame " + nome_ + (urgente_ ? " (urgente)" : "");
}

int Exame::valorCentavos() const { return urgente_ ? preco_ + preco_ / 2 : preco_; }

std::string Exame::laudo() const {
    if (resultado_.empty()) {
        throw ErroLaudoPendente(nome_, prazoLaudoDias());
    }
    return "Laudo de " + nome_ + ": " + resultado_;
}

int Exame::prazoLaudoDias() const { return urgente_ ? 1 : 3; }

int Exame::vivos() noexcept { return vivos_; }
int Exame::criados() noexcept { return criados_; }

}  // namespace clinica
