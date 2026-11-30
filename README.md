# Clínica — atendimentos e prontuário

Trabalho de Programação Orientada a Objetos, Unidade II, UFPB, 2026.2.

O projeto representa os atendimentos de uma clínica: consultas, exames e
procedimentos registrados no prontuário de cada paciente. Cada tipo de atendimento
terá sua própria descrição e regra de cobrança.

Esta versão contém consultas, exames e procedimentos. A consulta de retorno é
gratuita; o exame urgente custa 50% a mais e tem prazo de laudo de um dia, em vez
de três. O procedimento cobra o honorário mais o material gasto. O prontuário
guarda os atendimentos e calcula o total do paciente.

## Compilação

Requisitos: CMake 3.16 ou superior, Make e um compilador com suporte a C++17.

```sh
make        # configura e compila
make roda   # compila e executa a demonstração
make verifica # compila, executa e confere a última linha vivos=0
make limpa  # remove build/
```

As classes ficam na biblioteca `clinica_classes`, separada do executável
`clinica`. Os dois alvos usam os avisos exigidos pelo enunciado com `-Werror`.
O alvo `make verifica` também rejeita uma demonstração que termine com erro.
O Makefile chama somente o CMake, inclusive para executar e verificar a saída.

## Etapas de integração

Este repositório integra por etapas uma implementação já existente, produzida com
auxílio do Claude. Os commits registram a integração e as alterações realizadas
aqui; não representam a criação original daquele código.

1. Estrutura de compilação e base abstrata `Atendimento` (concluída).
2. Classe `Consulta` e sua regra de cobrança (concluída).
3. Interface `Laudavel` e classe `Exame` (concluída).
4. Classe `Procedimento` e sua regra de cobrança (concluída).
5. Classe `Prontuario`, posse dos atendimentos e operadores (concluída).
6. Demonstração, contrato com `static_assert` e alvo `make verifica` (etapa atual).
7. Documentação das decisões e validação final.

O registro de uso de IA está em [DECISAO.md](DECISAO.md).

## Classes integradas

| Classe | Papel | Herança |
| --- | --- | --- |
| `Atendimento` | Base abstrata com descrição, valor e resumo comum. | Base polimórfica, sem cópia e com destrutor virtual. |
| `Consulta` | Consulta médica com retorno gratuito e contadores de objetos. | Pública de `Atendimento`; concreta e `final`. |
| `Laudavel` | Contrato de entrega de laudo e prazo, sem estado. | Interface pura. |
| `Exame` | Exame com cobrança por urgência, resultado e contadores. | Pública de `Atendimento` e `Laudavel`; concreta e `final`. |
| `Procedimento` | Procedimento ambulatorial que soma honorário e material. | Pública de `Atendimento`; concreta e `final`. |
| `Prontuario` | Coleção dona dos atendimentos, com registro por `+=` e impressão por `<<`. | Privada de `std::vector<std::unique_ptr<Atendimento>>`. |

O programa percorre os atendimentos do prontuário por ponteiros da base. A entrega
do laudo recebe uma referência à interface `Laudavel`, sem consultar o tipo concreto.
O prontuário recebe a posse exclusiva no `+=` e destrói os atendimentos quando sai
do escopo. A coleção não expõe remoção ou substituição de registros; o resultado
de um exame ainda pode ser preenchido por quem possui uma referência ao exame.

## Saída da demonstração atual

```text
=== 1. o acervo polimorfico ===
  30/11/2026 | Consulta de Clinica Geral | Dr. Carlos Mendes | R$ 250,00
  30/11/2026 | Exame Hemograma completo | Lab. Dra. Ines Prado | R$ 35,00
  30/11/2026 | Procedimento Curativo simples (material R$ 15,50) | Enf. Paula Rocha | R$ 55,50
  total a cobrar: R$ 340,50
  Laudo de Hemograma completo: valores dentro da referencia (prazo: 3 dia(s))

=== 2. os operadores ===
  antes do +=: 3 atendimento(s)
  depois de dois +=: 5 atendimento(s)
  Prontuario de Ana Souza (5 atendimento(s))
    30/11/2026 | Consulta de Clinica Geral | Dr. Carlos Mendes | R$ 250,00
    30/11/2026 | Exame Hemograma completo | Lab. Dra. Ines Prado | R$ 35,00
    30/11/2026 | Procedimento Curativo simples (material R$ 15,50) | Enf. Paula Rocha | R$ 55,50
    14/12/2026 | Consulta de Clinica Geral (retorno) | Dr. Carlos Mendes | R$ 0,00
    14/12/2026 | Exame Glicemia de jejum (urgente) | Lab. Dra. Ines Prado | R$ 27,00
    total: R$ 367,50

=== 3. os contadores ===
  dentro do escopo: Consulta vivos=2 criados=2
  dentro do escopo: Exame vivos=2 criados=2
  dentro do escopo: Procedimento vivos=1 criados=1
  depois do escopo: Consulta vivos=0 criados=2
  depois do escopo: Exame vivos=0 criados=2
  depois do escopo: Procedimento vivos=0 criados=1
vivos=0
```
