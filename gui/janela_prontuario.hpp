#pragma once

#include <QWidget>

#include "clinica/prontuario.hpp"
#include "clinica/recusa.hpp"
#include "clinica/visao.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

class JanelaProntuario : public QWidget, public clinica::VisaoDoProntuario {
    Q_OBJECT

public:
    explicit JanelaProntuario(clinica::Prontuario& prontuario, QWidget* pai = nullptr);

    void mostrarProntuario(const clinica::Prontuario& prontuario) override;
    void mostrarRecusa(const clinica::Recusa& recusa) override;

private slots:
    void registrarExame();
    void verLaudo();

private:
    clinica::Prontuario& prontuario_;

    QLabel* titulo_;
    QLineEdit* campoData_;
    QLineEdit* campoNome_;
    QLineEdit* campoPreco_;
    QPushButton* botaoRegistrar_;
    QListWidget* lista_;
    QLabel* status_;
    QPushButton* botaoLaudo_;
};
