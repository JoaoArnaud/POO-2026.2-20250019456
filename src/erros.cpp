#include "clinica/erros.hpp"

#include <utility>

namespace clinica {

ErroRegistroVazio::ErroRegistroVazio()
    : ErroClinica("historico nao registra item vazio") {}

ErroLaudoPendente::ErroLaudoPendente(std::string exame, int prazoDias)
    : ErroClinica("laudo de " + exame + " ainda sem resultado"),
      exame_(std::move(exame)),
      prazoDias_(prazoDias) {}

const std::string& ErroLaudoPendente::exame() const noexcept { return exame_; }
int ErroLaudoPendente::prazoDias() const noexcept { return prazoDias_; }

ErroSemLaudo::ErroSemLaudo(std::string descricao)
    : ErroClinica(descricao + " nao emite laudo"), descricao_(std::move(descricao)) {}

const std::string& ErroSemLaudo::descricao() const noexcept { return descricao_; }

}  // namespace clinica
