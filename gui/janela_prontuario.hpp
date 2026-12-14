#pragma once

#include <QWidget>

#include "clinica/prontuario.hpp"
#include "clinica/recusa.hpp"
#include "clinica/visao.hpp"

class QLabel;
class QListWidget;

class JanelaProntuario : public QWidget, public clinica::VisaoDoProntuario {
    Q_OBJECT

public:
    explicit JanelaProntuario(clinica::Prontuario& prontuario, QWidget* pai = nullptr);

    void mostrarProntuario(const clinica::Prontuario& prontuario) override;
    void mostrarRecusa(const clinica::Recusa& recusa) override;

private:
    clinica::Prontuario& prontuario_;

    QLabel* titulo_;
    QListWidget* lista_;
    QLabel* status_;
};
