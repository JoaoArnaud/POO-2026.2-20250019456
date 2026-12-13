#pragma once

#include <string>

namespace clinica {

enum class Motivo { DataInvalida, NomeVazio, PrecoInvalido, PrecoZerado };

struct Recusa {
    Motivo motivo;
    std::string entrada;
};

std::string textoDoMotivo(Motivo motivo);

}  // namespace clinica
