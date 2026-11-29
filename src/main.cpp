#include <iostream>
#include <memory>

#include "clinica/atendimento.hpp"
#include "clinica/consulta.hpp"

int main() {
    {
        std::unique_ptr<clinica::Atendimento> consulta =
            std::make_unique<clinica::Consulta>(
                "30/11/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000);
        std::unique_ptr<clinica::Atendimento> retorno =
            std::make_unique<clinica::Consulta>(
                "14/12/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000, true);

        std::cout << *consulta << '\n';
        std::cout << *retorno << '\n';
        std::cout << "dentro do escopo: Consulta vivos=" << clinica::Consulta::vivos()
                  << " criados=" << clinica::Consulta::criados() << '\n';
    }

    std::cout << "depois do escopo: Consulta vivos=" << clinica::Consulta::vivos()
              << " criados=" << clinica::Consulta::criados() << '\n';
    std::cout << "vivos=" << clinica::Consulta::vivos() << '\n';
    return 0;
}
