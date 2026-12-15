#include "janela_prontuario.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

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
      status_(new QLabel(this)) {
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

    auto* coluna = new QVBoxLayout(this);
    coluna->addWidget(titulo_);
    coluna->addLayout(entrada);
    coluna->addWidget(lista_);
    coluna->addLayout(rodape);

    connect(botaoRegistrar_, &QPushButton::clicked, this, &JanelaProntuario::registrarExame);
    connect(campoPreco_, &QLineEdit::returnPressed, this, &JanelaProntuario::registrarExame);

    mostrarProntuario(prontuario_);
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
