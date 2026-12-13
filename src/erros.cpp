#include "clinica/erros.hpp"

#include <utility>

namespace clinica {

ErroRegistroVazio::ErroRegistroVazio()
    : ErroClinica("historico nao registra item vazio") {}

}  // namespace clinica
