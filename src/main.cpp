#include <iostream>
#include <memory>
#include <string>
#include <utility>

#include "clinica/atendimento.hpp"
#include "clinica/consulta.hpp"
#include "clinica/contrato.hpp"
#include "clinica/erros.hpp"
#include "clinica/exame.hpp"
#include "clinica/laudavel.hpp"
#include "clinica/procedimento.hpp"
#include "clinica/prontuario.hpp"
#include "clinica/servicos.hpp"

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

class VisaoTerminal final : public clinica::VisaoDoProntuario {
public:
    void mostrarProntuario(const clinica::Prontuario& prontuario) override {
        std::cout << "  " << prontuario << '\n';
    }

    void mostrarRecusa(const clinica::Recusa& recusa) override {
        std::cout << "  recusado: " << clinica::textoDoMotivo(recusa.motivo) << " (entrada: '"
                  << recusa.entrada << "')\n";
    }
};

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

    {
        std::cout << "\n=== 4. pedidos pelo terminal ===\n";
        clinica::Prontuario prontuario("Bruno Lima");
        prontuario += std::make_unique<clinica::Consulta>(
            "15/12/2026", "Dra. Marta Lins", "Cardiologia", 30000);

        VisaoTerminal visao;
        const std::string laboratorio = "Lab. Dra. Ines Prado";
        clinica::registrarPedido(
            prontuario, clinica::pedirExame("16/12/2026", "Colesterol total", "28,90", laboratorio),
            visao);
        clinica::registrarPedido(
            prontuario, clinica::pedirExame("32/13/2026", "Ureia", "20,00", laboratorio), visao);
        clinica::registrarPedido(
            prontuario, clinica::pedirExame("16/12/2026", "   ", "20,00", laboratorio), visao);
        clinica::registrarPedido(
            prontuario, clinica::pedirExame("16/12/2026", "Ureia", "vinte", laboratorio), visao);
        clinica::registrarPedido(
            prontuario, clinica::pedirExame("16/12/2026", "Ureia", "0,00", laboratorio), visao);

        for (const auto& atendimento : prontuario) {
            try {
                const std::string laudo = clinica::emitirLaudo(*atendimento);
                std::cout << "  " << laudo << '\n';
            } catch (const clinica::ErroLaudoPendente& erro) {
                std::cout << "  erro: " << erro.what() << " (prazo: " << erro.prazoDias()
                          << " dia(s))\n";
            } catch (const clinica::ErroClinica& erro) {
                std::cout << "  erro: " << erro.what() << '\n';
            }
        }
    }

    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
