#pragma once

#include <iosfwd>
#include <string>

namespace clinica {

class Atendimento {
public:
    virtual ~Atendimento() = default;

    Atendimento(const Atendimento&) = delete;
    Atendimento& operator=(const Atendimento&) = delete;

    std::string resumo() const;

    virtual std::string descricao() const = 0;
    virtual int valorCentavos() const = 0;

protected:
    Atendimento(std::string data, std::string responsavel);

private:
    std::string data_;
    std::string responsavel_;
};

std::ostream& operator<<(std::ostream& saida, const Atendimento& atendimento);
std::string formatarReais(int centavos);

}  // namespace clinica
