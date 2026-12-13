#pragma once

#include <memory>
#include <type_traits>
#include <vector>

#include "clinica/atendimento.hpp"
#include "clinica/consulta.hpp"
#include "clinica/exame.hpp"
#include "clinica/historico.hpp"
#include "clinica/laudavel.hpp"
#include "clinica/procedimento.hpp"
#include "clinica/prontuario.hpp"

static_assert(std::is_abstract_v<clinica::Atendimento>,
              "Atendimento deve ser uma base abstrata");
static_assert(std::has_virtual_destructor_v<clinica::Atendimento>,
              "Atendimento precisa de destrutor virtual para destruir pela base");
static_assert(!std::is_copy_constructible_v<clinica::Atendimento>,
              "Atendimento nao pode ser construido por copia");
static_assert(!std::is_copy_assignable_v<clinica::Atendimento>,
              "Atendimento nao pode permitir atribuicao por copia");
static_assert(!std::is_copy_constructible_v<clinica::Consulta>,
              "A proibicao de copia da base deve valer para Consulta");

static_assert(std::is_abstract_v<clinica::Laudavel>,
              "Laudavel deve representar um contrato abstrato");
static_assert(std::has_virtual_destructor_v<clinica::Laudavel>,
              "Laudavel deve ter destrutor virtual");
static_assert(sizeof(clinica::Laudavel) == sizeof(void*),
              "Laudavel deve ter apenas o ponteiro virtual, sem dados");

static_assert(!std::is_abstract_v<clinica::Consulta> && std::is_final_v<clinica::Consulta>,
              "Consulta deve ser concreta e final");
static_assert(!std::is_abstract_v<clinica::Exame> && std::is_final_v<clinica::Exame>,
              "Exame deve ser concreto e final");
static_assert(!std::is_abstract_v<clinica::Procedimento> &&
                  std::is_final_v<clinica::Procedimento>,
              "Procedimento deve ser concreto e final");

static_assert(std::is_convertible_v<clinica::Consulta*, clinica::Atendimento*>,
              "Consulta deve herdar publicamente de Atendimento");
static_assert(std::is_convertible_v<clinica::Exame*, clinica::Atendimento*>,
              "Exame deve herdar publicamente de Atendimento");
static_assert(std::is_convertible_v<clinica::Procedimento*, clinica::Atendimento*>,
              "Procedimento deve herdar publicamente de Atendimento");

static_assert(std::is_base_of_v<clinica::Atendimento, clinica::Exame>,
              "Exame deve derivar de Atendimento");
static_assert(std::is_base_of_v<clinica::Laudavel, clinica::Exame>,
              "Exame deve derivar de Laudavel");
static_assert(std::is_convertible_v<clinica::Exame*, clinica::Laudavel*>,
              "Exame deve herdar publicamente de Laudavel");

static_assert(std::is_base_of_v<std::vector<std::unique_ptr<clinica::Atendimento>>,
                                clinica::Prontuario>,
              "Prontuario deve derivar do vetor de ponteiros exclusivos");
static_assert(!std::is_convertible_v<clinica::Prontuario*,
                                     std::vector<std::unique_ptr<clinica::Atendimento>>*>,
              "Prontuario nao pode converter para o vetor: a heranca e privada");
static_assert(!std::is_convertible_v<clinica::Prontuario&,
                                     std::vector<std::unique_ptr<clinica::Atendimento>>&>,
              "A referencia ao Prontuario nao pode expor o vetor");

static_assert(std::is_base_of_v<clinica::Historico<clinica::Atendimento>, clinica::Prontuario>,
              "Prontuario deve ser um Historico de atendimentos");
static_assert(!std::is_convertible_v<clinica::Historico<clinica::Atendimento>*,
                                     std::vector<std::unique_ptr<clinica::Atendimento>>*>,
              "Historico nao pode converter para o vetor: a heranca e privada");
