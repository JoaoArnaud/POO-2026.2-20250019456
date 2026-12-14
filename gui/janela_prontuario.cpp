#include "janela_prontuario.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QString>
#include <QVBoxLayout>

JanelaProntuario::JanelaProntuario(clinica::Prontuario& prontuario, QWidget* pai)
    : QWidget(pai),
      prontuario_(prontuario),
      titulo_(new QLabel(this)),
      lista_(new QListWidget(this)),
      status_(new QLabel(this)) {
    setWindowTitle("Clinica - prontuario");
    titulo_->setText("Prontuario de " + QString::fromStdString(prontuario_.paciente()));

    auto* rodape = new QHBoxLayout;
    rodape->addWidget(status_, 1);

    auto* coluna = new QVBoxLayout(this);
    coluna->addWidget(titulo_);
    coluna->addWidget(lista_);
    coluna->addLayout(rodape);

    mostrarProntuario(prontuario_);
}

void JanelaProntuario::mostrarProntuario(const clinica::Prontuario& prontuario) {
    lista_->clear();
    for (const auto& atendimento : prontuario) {
        lista_->addItem(QString::fromStdString(atendimento->resumo()));
    }
    status_->setText("Total a cobrar: " +
                     QString::fromStdString(clinica::formatarReais(prontuario.totalCentavos())));
}

void JanelaProntuario::mostrarRecusa(const clinica::Recusa& recusa) {
    status_->setText("Recusado: " + QString::fromStdString(clinica::textoDoMotivo(recusa.motivo)));
}
