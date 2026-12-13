#include "clinica/recusa.hpp"

namespace clinica {

std::string textoDoMotivo(Motivo motivo) {
    switch (motivo) {
        case Motivo::DataInvalida:
            return "data invalida: use dd/mm/aaaa";
        case Motivo::NomeVazio:
            return "o nome do exame esta vazio";
        case Motivo::PrecoInvalido:
            return "preco invalido: escreva em reais, como 35,00";
        case Motivo::PrecoZerado:
            return "o preco do exame precisa ser maior que zero";
    }
    return "";
}

}  // namespace clinica
