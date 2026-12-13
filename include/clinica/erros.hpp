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

class ErroLaudoPendente final : public ErroClinica {
public:
    ErroLaudoPendente(std::string exame, int prazoDias);

    const std::string& exame() const noexcept;
    int prazoDias() const noexcept;

private:
    std::string exame_;
    int prazoDias_;
};

class ErroSemLaudo final : public ErroClinica {
public:
    explicit ErroSemLaudo(std::string descricao);

    const std::string& descricao() const noexcept;

private:
    std::string descricao_;
};

}  // namespace clinica
