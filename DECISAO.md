# Decisões do projeto

## Por que a base é abstrata?

A descrição e a cobrança dependem do atendimento realizado. A base `Atendimento`
guarda a data e o responsável, mas deixa `descricao()` e `valorCentavos()` para as
classes concretas. Seu método `resumo()` combina essas respostas numa apresentação
comum. A cópia é proibida e o destrutor é virtual para permitir a futura posse por
ponteiros da base.

## Por que cada herança é da forma que é?

Usei herança pública em `Consulta`, `Exame` e `Procedimento` porque são atendimentos e
podem ser usados pela base. No exame, usei também a interface `Laudavel`: além de
ser um atendimento, ele entrega um laudo com prazo. Assim, consigo consultar o
laudo sem depender da classe `Exame`, e a interface não duplica nenhum dado.

Usei herança privada no `Prontuario` porque ele usa um vetor para guardar os
atendimentos, mas não deve oferecer todas as operações de um vetor. Reexpus com
`using` apenas `size`, `empty`, `cbegin`, `cend` e o tipo do iterador constante.
Deixei de expor `erase`, `clear`, `pop_back`, `insert`, `resize` e `operator[]`,
para não permitir apagar, substituir ou inserir registros no meio pela coleção.
O resultado de um exame ainda pode ser preenchido por uma referência ao exame;
não trato os objetos apontados como imutáveis.

## Quem é dono de quê?

Deixei o prontuário como único dono dos atendimentos, usando
`std::vector<std::unique_ptr<Atendimento>>`. O `+=` recebe o ponteiro por valor e
transfere a posse para a coleção. Quando uso uma variável de ponteiro, passo com
`std::move`. Quando o prontuário sai do escopo, os ponteiros destroem os objetos
pela base, cujo destrutor é virtual. A referência à interface `Laudavel` só
consulta o exame e só pode ser usada enquanto ele estiver vivo.

## Por que cada operador é membro ou livre?

Fiz o `+=` como membro porque o lado esquerdo é o prontuário que recebe um novo
atendimento. Ele devolve `Prontuario&`, permitindo encadear os registros. O `<<`
é livre porque o lado esquerdo é o `std::ostream`, que não é uma classe minha.
Para imprimir, ele usa os métodos públicos dos atendimentos e do prontuário.

## Uso de assistentes de IA

- **Claude (Anthropic):** utilizei como apoio na documentação e em partes da
  lógica do código.
- **ChatGPT (OpenAI):** utilizei para
  organizar as etapas de integração deste
  repositório.

## Validação da primeira etapa

A biblioteca estática e o executável foram compilados separadamente com Apple
Clang, C++17 e todos os avisos exigidos, incluindo `-Werror`. A saída do programa
inicial foi conferida. Uma compilação auxiliar também verificou que a base é
abstrata, tem destrutor virtual e não permite atribuição por cópia.

O CMake não está instalado no ambiente utilizado nesta etapa. Portanto, a
compilação por `make` ainda não foi validada; foi conferida apenas a expansão dos
comandos com `make -n`. Os arquivos de teste e compilação foram gerados numa pasta
temporária, fora do repositório.
