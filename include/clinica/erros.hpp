#pragma once

#include <stdexcept>
#include <string>

namespace clinica {

class ErroClinica : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ErroRegistroVazio final : public ErroClinica {
public:
    ErroRegistroVazio();
};

}  // namespace clinica
