# Clínica — atendimentos e prontuário

Trabalho de Programação Orientada a Objetos, Unidade II, UFPB, 2026.2.

O projeto representa os atendimentos de uma clínica: consultas, exames e
procedimentos registrados no prontuário de cada paciente. Cada tipo de atendimento
terá sua própria descrição e regra de cobrança.

Esta versão contém a estrutura de compilação, a base abstrata `Atendimento` e a
classe `Consulta`. A consulta cobra o preço informado e o retorno é gratuito.
As demais classes e a demonstração completa serão integradas nas próximas etapas.

## Compilação

Requisitos: CMake 3.16 ou superior, Make e um compilador com suporte a C++17.

```sh
make        # configura e compila
make roda   # compila e executa a demonstração de consultas
make limpa  # remove build/
```

As classes ficam na biblioteca `clinica_classes`, separada do executável
`clinica`. Os dois alvos usam os avisos exigidos pelo enunciado com `-Werror`.
O alvo `make verifica` será adicionado com a demonstração e os contadores.

## Etapas de integração

Este repositório integra por etapas uma implementação já existente, produzida com
auxílio do Claude. Os commits registram a integração e as alterações realizadas
aqui; não representam a criação original daquele código.

1. Estrutura de compilação e base abstrata `Atendimento` (concluída).
2. Classe `Consulta` e sua regra de cobrança (etapa atual).
3. Interface `Laudavel` e classe `Exame`.
4. Classe `Procedimento` e sua regra de cobrança.
5. Classe `Prontuario`, posse dos atendimentos e operadores.
6. Demonstração, contrato com `static_assert` e alvo `make verifica`.
7. Documentação das decisões e validação final.

O registro de uso de IA está em [DECISAO.md](DECISAO.md).

## Classes integradas

| Classe | Papel | Herança |
| --- | --- | --- |
| `Atendimento` | Base abstrata com descrição, valor e resumo comum. | Base polimórfica, sem cópia e com destrutor virtual. |
| `Consulta` | Consulta médica com retorno gratuito e contadores de objetos. | Pública de `Atendimento`; concreta e `final`. |

O programa cria uma consulta comum e um retorno com `std::make_unique`, mantendo
a posse em `std::unique_ptr<Atendimento>`. Os contadores mostram a destruição dos
dois objetos pela base ao sair do escopo.

## Saída da demonstração atual

```text
30/11/2026 | Consulta de Clinica Geral | Dr. Carlos Mendes | R$ 250,00
14/12/2026 | Consulta de Clinica Geral (retorno) | Dr. Carlos Mendes | R$ 0,00
dentro do escopo: Consulta vivos=2 criados=2
depois do escopo: Consulta vivos=0 criados=2
vivos=0
```
