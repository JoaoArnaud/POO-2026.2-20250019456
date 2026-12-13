#pragma once

#include <string>

#include "clinica/atendimento.hpp"

namespace clinica {

std::string emitirLaudo(const Atendimento& atendimento);

}  // namespace clinica
