# Trabalho 2 - Trabalho de van Emde Boas

Disciplina: Estruturas de Dados Avançadas (CKP8077) - 2026.2

Alunos:

- Roberto Sergio Ribeiro de Meneses - 602390
- Erlanio Freire Barros - 603446

## Visão geral

O projeto implementa uma estrutura van Emde Boas esparsa para inteiros não negativos de 32 bits. Ela oferece inclusão, remoção de ocorrências, busca de sucessor e predecessor, e impressão ordenada. Chaves repetidas são representadas uma vez na árvore e associadas a uma contagem.

A decomposição da árvore cria clusters e resumos sob demanda. Os clusters são armazenados em uma tabela hash própria, com endereçamento aberto, sondagem linear e redimensionamento. A função hash divide a chave em quatro bytes e combina por XOR valores de quatro tabelas aleatórias compartilhadas.

## Compilação e execução

É necessário ter `make` e um compilador C++ compatível com C++20, como `g++` ou Clang. Na pasta raiz do projeto, compile com:

```sh
make build
```

Para executar usando um arquivo de entrada, informe seu caminho com `INPUT`:

```sh
make run INPUT=tests/teste01.in
```

Por padrão, `INPUT` vale `entrada.in`. Também é possível compilar manualmente:

```sh
g++ -std=c++20 -Wall -Wextra -pedantic \
  src/main.cpp src/core/HashFunction.cpp src/core/VanEmdeBoas.cpp \
  -o programa
```

Depois, passe o arquivo pela entrada padrão:

```sh
./programa < tests/teste01.in
```

## Uso do programa

O programa lê uma operação por linha. Os comandos de alteração não imprimem resultado:

```text
INC 10
INC 10
REM 10
```

- `INC N`: adiciona uma ocorrência de `N`.
- `REM N`: remove uma ocorrência, se `N` estiver presente.
- `SUC N`: imprime a operação e, na linha seguinte, o menor valor maior que `N`, ou `inf`.
- `PRE N`: imprime a operação e, na linha seguinte, o maior valor menor que `N`, ou `-inf`.
- `IMP`: imprime a operação e, na linha seguinte, os valores em ordem crescente, repetidos conforme suas contagens. Se a árvore estiver vazia, essa segunda linha fica em branco.

Exemplo de entrada:

```text
INC 10
INC 10
INC 20
REM 10
SUC 10
PRE 20
IMP
```

Saída correspondente:

```text
SUC 10
20
PRE 20
10
IMP
10, 20
```

## Exemplo completo

Os exemplos abaixo executam entradas incluídas em `tests/` e salvam a saída em arquivos `.out` separados. A opção `-s` evita que o próprio `make` imprima o comando de execução junto com a saída redirecionada.

### Exemplo 1: `teste01.in`

```sh
make -s run INPUT=tests/teste01.in > tests/saida1.out
diff -u tests/teste01.out tests/saida1.out
```

Esse caso insere valores em ordem crescente e imprime a estrutura após cada inclusão.

### Exemplo 2: `teste04.in`

```sh
make -s run INPUT=tests/teste04.in > tests/saida2.out
diff -u tests/teste04.out tests/saida2.out
```

Esse caso verifica sucessor e remoções, e depois imprime as chaves restantes.

### Exemplo 3: `teste06.in`

```sh
make -s run INPUT=tests/teste06.in > tests/saida3.out
diff -u tests/teste06.out tests/saida3.out
```

Esse caso cobre a estrutura vazia, duplicatas e valores nos limites de 32 bits.

Se `diff` não imprimir diferenças, a saída gerada corresponde ao arquivo esperado. Para ver a saída sem comparar, use, por exemplo:

```sh
cat tests/saida1.out
```

## Organização do projeto

```text
.
├── Makefile
├── README.md
├── src/
│   ├── main.cpp
│   └── core/
│       ├── HashFunction.cpp
│       ├── HashFunction.hpp
│       ├── HashTable.hpp
│       ├── VanEmdeBoas.cpp
│       └── VanEmdeBoas.hpp
└── tests/
    ├── teste01.in ... teste08.in
    ├── teste01.out ... teste07.out
    ├── test_hash_function.cpp
    ├── test_hash_table.cpp
    └── test_van_emde_boas.cpp
```

- `src/main.cpp`: interpreta as operações e formata a saída.
- `src/core/VanEmdeBoas.hpp` e `src/core/VanEmdeBoas.cpp`: declaração e implementação da estrutura recursiva, suas operações e contagem de ocorrências na raiz.
- `src/core/HashTable.hpp`: tabela hash genérica própria para armazenar os clusters.
- `src/core/HashFunction.hpp` e `src/core/HashFunction.cpp`: declara e implementa o hashing por tabulação simples.
- `tests/*.in` e `tests/*.out`: entradas e saídas esperadas dos testes funcionais.
- `tests/test_*.cpp`: testes unitários da função hash, tabela hash e estrutura van Emde Boas.
- `Makefile`: regras de compilação, execução e testes.

## Estratégia de persistência

A árvore guarda `minimum` e `maximum` em cada nó. Os demais valores são divididos em partes alta e baixa; cada nó cria clusters apenas quando precisa deles, e um resumo registra quais clusters existem. Ao remover o último valor de um cluster, o cluster e sua entrada no resumo são removidos.

Na raiz, um mapa associa cada chave distinta à sua quantidade de ocorrências. Inserções repetidas incrementam a contagem; remoções decrementam a contagem e só retiram a chave da árvore quando ela chega a zero. Os nós recursivos dos clusters mantêm apenas a presença das chaves necessárias à decomposição.

Os clusters são armazenados em `HashTable`, que usa sondagem linear e dobra ou reduz sua capacidade conforme a ocupação. A função de hashing compartilha quatro tabelas de valores aleatórios entre as instâncias da tabela hash.

## Complexidade

Considere `w = 32` bits e `n` chaves distintas presentes:

- `contains`, `insert`, `remove`, `successor` e `predecessor` seguem a decomposição recursiva van Emde Boas. Com operações esperadas `O(1)` da tabela hash, o custo esperado é `O(log w)` por operação; como `w` é fixo em 32, a profundidade recursiva é limitada.
- A atualização ou consulta da contagem na raiz usa `std::unordered_map`, com custo esperado `O(1)`.
- `IMP` percorre as chaves distintas em ordem e emite cada ocorrência. Seu custo é `O(d log w + m)`, onde `d` é o número de chaves distintas e `m` é o número total de ocorrências impressas.
- A estrutura esparsa usa espaço proporcional às chaves distintas para `w` fixo, além das estruturas recursivas e tabelas hash necessárias. A capacidade das tabelas cresce e diminui por fatores de dois.

## Testes

As entradas funcionais estão na pasta `tests/`, com nomes de `teste01.in` a `teste08.in`. Há saídas esperadas correspondentes de `teste01.out` a `teste07.out`; `teste08.in` não possui arquivo `.out` no repositório.

Para executar uma entrada diretamente com o programa compilado:

```sh
./programa < tests/teste01.in
```

Para executar e salvar a saída gerada:

```sh
./programa < tests/teste01.in > tests/saida1.out
```

Para comparar a saída com a esperada:

```sh
diff -u tests/teste01.out tests/saida1.out
```

O alvo `make test` compila o programa, executa todos os arquivos `tests/*.in` e compara aqueles que possuem um `.out` de mesmo nome:

```sh
make test
```

Os testes unitários da tabela hash, do hashing e da árvore são executados separadamente por:

```sh
make unit-test
```
