#include <iostream>
#include <memory>

#include "clinica/atendimento.hpp"
#include "clinica/consulta.hpp"
#include "clinica/exame.hpp"
#include "clinica/laudavel.hpp"
#include "clinica/procedimento.hpp"

namespace {

void imprimirLaudo(const clinica::Laudavel& laudavel) {
    std::cout << laudavel.laudo() << " (prazo: " << laudavel.prazoLaudoDias()
              << " dia(s))\n";
}

}  // namespace

int main() {
    {
        std::unique_ptr<clinica::Atendimento> consulta =
            std::make_unique<clinica::Consulta>(
                "30/11/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000);
        std::unique_ptr<clinica::Atendimento> retorno =
            std::make_unique<clinica::Consulta>(
                "14/12/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000, true);
        auto hemograma = std::make_unique<clinica::Exame>(
            "30/11/2026", "Lab. Dra. Ines Prado", "Hemograma completo", 3500);
        auto urgente = std::make_unique<clinica::Exame>(
            "30/11/2026", "Lab. Dra. Ines Prado", "Glicemia de jejum", 1800, true);
        std::unique_ptr<clinica::Atendimento> procedimento =
            std::make_unique<clinica::Procedimento>(
                "30/11/2026", "Enf. Paula Rocha", "Curativo simples", 4000, 1550);

        std::cout << *consulta << '\n';
        std::cout << *retorno << '\n';
        std::cout << *hemograma << '\n';
        std::cout << *urgente << '\n';
        std::cout << *procedimento << '\n';
        imprimirLaudo(*hemograma);
        hemograma->registrarResultado("valores dentro da referencia");
        imprimirLaudo(*hemograma);
        imprimirLaudo(*urgente);
        std::cout << "dentro do escopo: Consulta vivos=" << clinica::Consulta::vivos()
                  << " criados=" << clinica::Consulta::criados() << '\n';
        std::cout << "dentro do escopo: Exame vivos=" << clinica::Exame::vivos()
                  << " criados=" << clinica::Exame::criados() << '\n';
        std::cout << "dentro do escopo: Procedimento vivos=" << clinica::Procedimento::vivos()
                  << " criados=" << clinica::Procedimento::criados() << '\n';
    }

    std::cout << "depois do escopo: Consulta vivos=" << clinica::Consulta::vivos()
              << " criados=" << clinica::Consulta::criados() << '\n';
    std::cout << "depois do escopo: Exame vivos=" << clinica::Exame::vivos()
              << " criados=" << clinica::Exame::criados() << '\n';
    std::cout << "depois do escopo: Procedimento vivos=" << clinica::Procedimento::vivos()
              << " criados=" << clinica::Procedimento::criados() << '\n';
    std::cout << "vivos=" << clinica::Consulta::vivos() + clinica::Exame::vivos() +
                                 clinica::Procedimento::vivos()
              << '\n';
    return 0;
}
