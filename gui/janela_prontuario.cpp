#include "janela_prontuario.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

#include <cstddef>
#include <iterator>

#include "clinica/erros.hpp"
#include "clinica/servicos.hpp"

JanelaProntuario::JanelaProntuario(clinica::Prontuario& prontuario, QWidget* pai)
    : QWidget(pai),
      prontuario_(prontuario),
      titulo_(new QLabel(this)),
      campoData_(new QLineEdit(this)),
      campoNome_(new QLineEdit(this)),
      campoPreco_(new QLineEdit(this)),
      botaoRegistrar_(new QPushButton("Registrar exame", this)),
      lista_(new QListWidget(this)),
      status_(new QLabel(this)),
      botaoLaudo_(new QPushButton("Ver laudo", this)) {
    setWindowTitle("Clinica - prontuario");
    titulo_->setText("Prontuario de " + QString::fromStdString(prontuario_.paciente()));
    campoData_->setPlaceholderText("data (dd/mm/aaaa)");
    campoNome_->setPlaceholderText("nome do exame");
    campoPreco_->setPlaceholderText("preco (ex.: 35,00)");

    auto* entrada = new QHBoxLayout;
    entrada->addWidget(campoData_);
    entrada->addWidget(campoNome_);
    entrada->addWidget(campoPreco_);
    entrada->addWidget(botaoRegistrar_);

    auto* rodape = new QHBoxLayout;
    rodape->addWidget(status_, 1);
    rodape->addWidget(botaoLaudo_);

    auto* coluna = new QVBoxLayout(this);
    coluna->addWidget(titulo_);
    coluna->addLayout(entrada);
    coluna->addWidget(lista_);
    coluna->addLayout(rodape);

    connect(botaoRegistrar_, &QPushButton::clicked, this, &JanelaProntuario::registrarExame);
    connect(campoPreco_, &QLineEdit::returnPressed, this, &JanelaProntuario::registrarExame);
    connect(botaoLaudo_, &QPushButton::clicked, this, &JanelaProntuario::verLaudo);

    mostrarProntuario(prontuario_);
    status_->setText("Registre um exame, ou selecione um item e clique em Ver laudo.");
}

void JanelaProntuario::mostrarProntuario(const clinica::Prontuario& prontuario) {
    lista_->clear();
    for (const auto& atendimento : prontuario) {
        lista_->addItem(QString::fromStdString(atendimento->resumo()));
    }
    campoNome_->clear();
    campoPreco_->clear();
    status_->setText("Total a cobrar: " +
                     QString::fromStdString(clinica::formatarReais(prontuario.totalCentavos())));
}

void JanelaProntuario::mostrarRecusa(const clinica::Recusa& recusa) {
    status_->setText("Recusado: " + QString::fromStdString(clinica::textoDoMotivo(recusa.motivo)));
}

void JanelaProntuario::registrarExame() {
    clinica::registrarPedido(prontuario_,
                             clinica::pedirExame(campoData_->text().toStdString(),
                                                 campoNome_->text().toStdString(),
                                                 campoPreco_->text().toStdString(),
                                                 "Lab. Dra. Ines Prado"),
                             *this);
}

void JanelaProntuario::verLaudo() {
    const int linha = lista_->currentRow();
    if (linha < 0 || static_cast<std::size_t>(linha) >= prontuario_.size()) {
        status_->setText("Selecione um atendimento na lista.");
        return;
    }
    const clinica::Atendimento& atendimento = **std::next(prontuario_.begin(), linha);

    try {
        QMessageBox::information(this, "Laudo",
                                 QString::fromStdString(clinica::emitirLaudo(atendimento)));
    } catch (const clinica::ErroLaudoPendente& erro) {
        QMessageBox::warning(this, "Laudo pendente",
                             QString::fromStdString(erro.what()) + "\nPrazo de entrega: " +
                                 QString::number(erro.prazoDias()) + " dia(s).");
    } catch (const clinica::ErroClinica& erro) {
        QMessageBox::warning(this, "Sem laudo", QString::fromStdString(erro.what()));
    }
}
