# Clínica — atendimentos e prontuário

Trabalho de Programação Orientada a Objetos, Unidade II, UFPB, 2026.2.

O projeto representa os atendimentos de uma clínica: consultas, exames e
procedimentos registrados no prontuário de cada paciente. Cada tipo de atendimento
terá sua própria descrição e regra de cobrança.

Esta versão inicial contém a estrutura de compilação e a base abstrata
`Atendimento`. As classes concretas e a demonstração serão integradas nas próximas
etapas.

## Compilação

Requisitos: CMake 3.16 ou superior, Make e um compilador com suporte a C++17.

```sh
make        # configura e compila
make roda   # compila e executa o programa inicial
make limpa  # remove build/
```

As classes ficam na biblioteca `clinica_classes`, separada do executável
`clinica`. Os dois alvos usam os avisos exigidos pelo enunciado com `-Werror`.
O alvo `make verifica` será adicionado com a demonstração e os contadores.

## Etapas de integração

Este repositório integra por etapas uma implementação já existente, produzida com
auxílio do Claude. Os commits registram a integração e as alterações realizadas
aqui; não representam a criação original daquele código.

1. Estrutura de compilação e base abstrata `Atendimento` (etapa atual).
2. Classe `Consulta` e sua regra de cobrança.
3. Interface `Laudavel` e classe `Exame`.
4. Classe `Procedimento` e sua regra de cobrança.
5. Classe `Prontuario`, posse dos atendimentos e operadores.
6. Demonstração, contrato com `static_assert` e alvo `make verifica`.
7. Documentação das decisões e validação final.

O registro de uso de IA está em [DECISAO.md](DECISAO.md).
