#pragma once

#include <memory>
#include <string>
#include <variant>

#include "clinica/atendimento.hpp"
#include "clinica/exame.hpp"
#include "clinica/prontuario.hpp"
#include "clinica/recusa.hpp"
#include "clinica/visao.hpp"

namespace clinica {

using ResultadoDoPedido = std::variant<std::unique_ptr<Exame>, Recusa>;

ResultadoDoPedido pedirExame(const std::string& data, const std::string& nome,
                             const std::string& preco, const std::string& responsavel);

void registrarPedido(Prontuario& prontuario, ResultadoDoPedido pedido,
                     VisaoDoProntuario& visao);

std::string emitirLaudo(const Atendimento& atendimento);

}  // namespace clinica
