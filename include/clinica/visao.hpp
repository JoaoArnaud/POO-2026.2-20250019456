#pragma once

#include "clinica/recusa.hpp"

namespace clinica {

class Prontuario;

class VisaoDoProntuario {
public:
    virtual ~VisaoDoProntuario() = default;

    virtual void mostrarProntuario(const Prontuario& prontuario) = 0;
    virtual void mostrarRecusa(const Recusa& recusa) = 0;
};

}  // namespace clinica
