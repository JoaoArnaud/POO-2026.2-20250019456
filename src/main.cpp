#include <iostream>
#include <memory>
#include <utility>

#include "clinica/atendimento.hpp"
#include "clinica/consulta.hpp"
#include "clinica/contrato.hpp"
#include "clinica/exame.hpp"
#include "clinica/laudavel.hpp"
#include "clinica/procedimento.hpp"
#include "clinica/prontuario.hpp"

namespace {

void imprimirLaudo(const clinica::Laudavel& laudavel) {
    std::cout << "  " << laudavel.laudo() << " (prazo: " << laudavel.prazoLaudoDias()
              << " dia(s))\n";
}

void imprimirContadores(const char* momento) {
    std::cout << "  " << momento << ": Consulta vivos=" << clinica::Consulta::vivos()
              << " criados=" << clinica::Consulta::criados() << '\n';
    std::cout << "  " << momento << ": Exame vivos=" << clinica::Exame::vivos()
              << " criados=" << clinica::Exame::criados() << '\n';
    std::cout << "  " << momento << ": Procedimento vivos=" << clinica::Procedimento::vivos()
              << " criados=" << clinica::Procedimento::criados() << '\n';
}

int totalVivos() {
    return clinica::Consulta::vivos() + clinica::Exame::vivos() + clinica::Procedimento::vivos();
}

}  // namespace

int main() {
    {
        std::cout << "=== 1. o acervo polimorfico ===\n";
        clinica::Prontuario prontuario("Ana Souza");
        prontuario += std::make_unique<clinica::Consulta>(
            "30/11/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000);

        auto hemograma = std::make_unique<clinica::Exame>(
            "30/11/2026", "Lab. Dra. Ines Prado", "Hemograma completo", 3500);
        hemograma->registrarResultado("valores dentro da referencia");
        const clinica::Laudavel& laudo = *hemograma;
        prontuario += std::move(hemograma);

        prontuario += std::make_unique<clinica::Procedimento>(
            "30/11/2026", "Enf. Paula Rocha", "Curativo simples", 4000, 1550);

        for (const auto& atendimento : prontuario) {
            std::cout << "  " << atendimento->resumo() << '\n';
        }
        std::cout << "  total a cobrar: " << clinica::formatarReais(prontuario.totalCentavos())
                  << '\n';
        imprimirLaudo(laudo);

        std::cout << "\n=== 2. os operadores ===\n";
        std::cout << "  antes do +=: " << prontuario.size() << " atendimento(s)\n";
        (prontuario += std::make_unique<clinica::Consulta>(
             "14/12/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000, true)) +=
            std::make_unique<clinica::Exame>(
                "14/12/2026", "Lab. Dra. Ines Prado", "Glicemia de jejum", 1800, true);
        std::cout << "  depois de dois +=: " << prontuario.size() << " atendimento(s)\n";
        std::cout << "  " << prontuario << '\n';

        std::cout << "\n=== 3. os contadores ===\n";
        imprimirContadores("dentro do escopo");
    }

    imprimirContadores("depois do escopo");
    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
