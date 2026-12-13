#include "clinica/servicos.hpp"

#include "clinica/erros.hpp"
#include "clinica/laudavel.hpp"

namespace clinica {

std::string emitirLaudo(const Atendimento& atendimento) {
    const auto* laudavel = dynamic_cast<const Laudavel*>(&atendimento);
    if (laudavel == nullptr) {
        throw ErroSemLaudo(atendimento.descricao());
    }
    return laudavel->laudo() + " (prazo: " + std::to_string(laudavel->prazoLaudoDias()) +
           " dia(s))";
}

}  // namespace clinica
