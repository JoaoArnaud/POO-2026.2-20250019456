#pragma once

#include <memory>
#include <string>
#include <variant>

#include "clinica/atendimento.hpp"
#include "clinica/exame.hpp"
#include "clinica/recusa.hpp"

namespace clinica {

using ResultadoDoPedido = std::variant<std::unique_ptr<Exame>, Recusa>;

ResultadoDoPedido pedirExame(const std::string& data, const std::string& nome,
                             const std::string& preco, const std::string& responsavel);

std::string emitirLaudo(const Atendimento& atendimento);

}  // namespace clinica
