# Decisões do projeto

## Por que a base é abstrata?

A descrição e a cobrança dependem do atendimento realizado. A base `Atendimento`
guarda a data e o responsável, mas deixa `descricao()` e `valorCentavos()` para as
classes concretas. Seu método `resumo()` combina essas respostas numa apresentação
comum. Se eu deixasse um valor padrão de zero na base, poderia esquecer a regra
de cobrança de um atendimento e não perceber o erro na compilação. Proibi a cópia
e usei destrutor virtual porque os objetos ficam em ponteiros da base.

## Por que cada herança é da forma que é?

Usei herança pública em `Consulta`, `Exame` e `Procedimento` porque são
atendimentos e podem ser usados pela base. Usei herança múltipla no `Exame`
porque, além de ser um atendimento, ele cumpre a interface `Laudavel` e entrega
um laudo com prazo. Assim, consigo consultar o laudo sem depender da classe
`Exame`, e a interface não duplica nenhum dado.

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

## Bônus

Não usei herança virtual nem posse compartilhada. Neste desenho não tenho um
diamante, e cada atendimento pertence a um único prontuário. Por isso mantive
a posse exclusiva com `unique_ptr`.

## Unidade III — o segundo front-end

### 9. O que mudou de lugar no seu código para que a GUI fosse possível?

Nada precisou mudar de lugar. Desde a `v1.0` as classes do domínio ficam na
biblioteca `clinica_classes`, que não conhece `std::cout`, e o `main` só monta os
exemplos e imprime. O que a janela exigiu foi acrescentar ao núcleo o que os dois
front-ends precisam fazer do mesmo jeito e que antes não existia em lugar nenhum:
validar um pedido de exame (`pedirExame`) e transformar o motivo de uma recusa em
texto (`textoDoMotivo`).

### 10. Como se liga e desliga a GUI, e o que acontece com o find_package quando ela está desligada?

A opção é `CLINICA_GUI`, ligada por padrão. Para desligar: `make GUI=OFF` ou
`cmake -S . -B build -DCLINICA_GUI=OFF`. Para ligar: `make` ou
`cmake -S . -B build -DCLINICA_GUI=ON` (no macOS, com
`-DCMAKE_PREFIX_PATH=$(brew --prefix qt)`, que o Makefile já passa). O
`find_package(Qt6)`, o `CMAKE_AUTOMOC` e o alvo `clinica_gui` ficam dentro do
`if(CLINICA_GUI)`, então com a opção desligada o Qt não é procurado: configurando
com `-DCMAKE_DISABLE_FIND_PACKAGE_Qt6=ON` o projeto constrói, e o CMake avisa
que essa variável nem foi usada.

### 11. O Qt cria widgets com new e você não escreve delete. Isso contradiz o que você aprendeu sobre posse?

Não contradiz. A árvore de objetos do Qt é uma disciplina de posse, assim como o
`unique_ptr` é outra: cada widget nasce com a janela como pai e é destruído no
destrutor dela. No meu projeto, o `main` da GUI é dono do `Prontuario`, o
`Prontuario` é dono dos atendimentos por `unique_ptr`, e a `JanelaProntuario` é
dona dos seus widgets pela árvore do Qt. A janela só guarda uma referência ao
prontuário. A fronteira é o `mostrarProntuario`: ele cria um item da lista com uma
cópia do `resumo()` de cada atendimento, sem transferir posse nenhuma.

### 12. O Qt proíbe duas bases QObject em vez de resolvê-las com herança virtual. Por quê?

Porque um `QObject` tem identidade: um nome, um pai, uma lista de filhos e um
conjunto de conexões. A minha `JanelaProntuario` é um objeto só: é o pai dos
widgets e é quem recebe o `clicked` dos dois botões. Uma classe que derivasse de
`QWidget` e de `QLabel` carregaria duas cópias disso, com dois pais e dois
conjuntos de conexões, e não daria para dizer qual das duas é o objeto. Por isso
o Qt proíbe o caso em vez de tentar juntar as duas cópias.

## O que o compilador disse

Compilado com Apple Clang 21 no macOS, por isso os textos não são iguais aos do
GCC citados no enunciado.

### Quebra 1 · AUTOMOC desligado

Etapa: ligação. Todos os `.cpp` compilaram; quem falhou foi o ligador, ao montar
o `clinica_gui`.

```text
[100%] Linking CXX executable clinica_gui
Undefined symbols for architecture arm64:
  "vtable for JanelaProntuario", referenced from:
      JanelaProntuario::JanelaProntuario(clinica::Prontuario&, QWidget*) in janela_prontuario.cpp.o
   NOTE: a missing vtable usually means the first non-inline virtual member function has no definition.
ld: symbol(s) not found for architecture arm64
clang++: error: linker command failed with exit code 1 (use -v to see invocation)
```

### Quebra 2 · VisaoDoProntuario antes de QWidget

```text
In file included from /Users/joaoandre/repos/POO-2026.2-20250019456/build/clinica_gui_autogen/mocs_compilation.cpp:2:
/Users/joaoandre/repos/POO-2026.2-20250019456/build/clinica_gui_autogen/DMHXEJ42XS/moc_janela_prontuario.cpp:61:34: error: no member named 'staticMetaObject' in 'clinica::VisaoDoProntuario'; did you mean simply 'staticMetaObject'?
   61 |     QMetaObject::SuperData::link<clinica::VisaoDoProntuario::staticMetaObject>(),
      |                                  ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
      |                                  staticMetaObject
```

### Quebra 3 · Uma classe derivando de QWidget e de QLabel

Mensagem do moc, que é só um aviso:

```text
AutoMoc: /Users/joaoandre/repos/POO-2026.2-20250019456/gui/rotulo_duplo.hpp:8:1: warning: Class RotuloDuplo inherits from two QObject subclasses QWidget and QLabel. This is not supported!
```

Mensagem do compilador. Antes dela vem `direct base 'QWidget' is inaccessible due
to ambiguity`, um aviso que o portão `-Werror` transforma em erro; a do diamante
com o `QObject` é esta:

```text
/Users/joaoandre/repos/POO-2026.2-20250019456/build/clinica_gui_autogen/DMHXEJ42XS/moc_rotulo_duplo.cpp:66:16: error: ambiguous cast from base 'QObject' to derived 'RotuloDuplo':
    QObject -> QWidget -> class RotuloDuplo
    QObject -> QWidget -> QFrame -> QLabel -> class RotuloDuplo
   66 |     auto *_t = static_cast<RotuloDuplo *>(_o);
      |                ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
```

## Uso de assistentes de IA

- **Claude (Anthropic):** utilizei como apoio na documentação e em partes da
  lógica do código.
- **ChatGPT (OpenAI):** utilizei para organizar as etapas, integrar as classes
  já existentes ao repositório, revisar partes da lógica e conferir a compilação,
  o contrato e a documentação. Utilizei também para ajudar nos commits.
- **O que precisei corrigir na ajuda:** o texto tratava o iterador constante como
  se também tornasse os atendimentos imutáveis. Ajustei essa explicação, porque
  ainda posso preencher o resultado de um exame por uma referência a ele. A
  formatação de valores negativos também saía errada; corrigi o sinal e os
  centavos e conferi esses casos na validação.

## Validação

Com auxílio do ChatGPT, validei a compilação com Apple Clang 21, C++17 e todos os
avisos exigidos, incluindo `-Werror`. Usei o CMake 3.31.10 em um ambiente
temporário de ferramentas, fora do repositório. Não testei com GCC.

Conferi as regras de cobrança, os laudos, a transferência de posse, a rejeição de
ponteiro vazio e os contadores. Também conferi que o alvo de verificação rejeita
uma última linha incorreta e um programa que retorne erro. Os arquivos auxiliares
de teste ficaram numa pasta temporária, fora do repositório.

Rodei `make limpa`, `make verifica` e `make roda` numa cópia limpa do projeto.
Todos passaram, e a saída corresponde ao README e termina em `vivos=0`. Conferi
também que o contrato impede compilar se eu liberar a atribuição por cópia na
base, remover o `final` do exame, adicionar estado à interface ou tornar pública
a herança do prontuário.
