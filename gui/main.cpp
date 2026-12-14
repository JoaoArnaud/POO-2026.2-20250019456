#include <QApplication>

#include <memory>
#include <utility>

#include "clinica/consulta.hpp"
#include "clinica/exame.hpp"
#include "clinica/prontuario.hpp"
#include "janela_prontuario.hpp"

int main(int argc, char* argv[]) {
    QApplication aplicacao(argc, argv);

    clinica::Prontuario prontuario("Ana Souza");
    prontuario += std::make_unique<clinica::Consulta>(
        "30/11/2026", "Dr. Carlos Mendes", "Clinica Geral", 25000);
    auto hemograma = std::make_unique<clinica::Exame>(
        "30/11/2026", "Lab. Dra. Ines Prado", "Hemograma completo", 3500);
    hemograma->registrarResultado("valores dentro da referencia");
    prontuario += std::move(hemograma);

    JanelaProntuario janela(prontuario);
    janela.resize(760, 420);
    janela.show();
    return aplicacao.exec();
}
