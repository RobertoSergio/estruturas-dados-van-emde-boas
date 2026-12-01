# Trabalho 2 - Árvore van Emde Boas

Disciplina: Estruturas de Dados Avançadas (CKP8077) - 2026.2

Alunos:

- Roberto Sergio Ribeiro de Meneses - 602390
- Erlanio Freire Barros - 603446

## Visão geral

O projeto implementa uma árvore van Emde Boas esparsa para inteiros não negativos de 32 bits, utilizando C++20.

A estrutura permite inclusão, remoção, busca de sucessor e predecessor e impressão ordenada. Chaves repetidas são armazenadas uma única vez na árvore, associadas à sua quantidade de ocorrências.

Os clusters, resumos e tabelas de dispersão são criados sob demanda e liberados quando ficam vazios. Para armazenar os clusters e as contagens de ocorrências, foi implementada uma tabela de dispersão própria, utilizando endereçamento aberto, sondagem linear, table doubling e table halving.

A função de dispersão utiliza Simple Tabulation Hashing, dividindo a chave em quatro bytes e combinando, por XOR, os valores de quatro tabelas aleatórias compartilhadas.

## Compilação e execução

### Ambiente

- Linguagem: C++20
- Compilador: g++
- Ferramenta de compilação: GNU Make
- Ambiente de desenvolvimento e testes: Linux (WSL)

### Compilação

Na pasta raiz do projeto, execute:

```sh
make build
```

Para executar o programa utilizando um arquivo de entrada:

```sh
make run INPUT=tests/oficiais/teste01.in
```

Por padrão, a variável `INPUT` utiliza o arquivo `entrada.in`.

Também é possível executar o programa diretamente:

```sh
./programa < tests/oficiais/teste01.in
```

Para realizar a compilação manualmente:

```sh
g++ -std=c++20 -Wall -Wextra -pedantic \
  src/main.cpp src/core/HashFunction.cpp src/core/VanEmdeBoas.cpp \
  -o programa
```

Para remover os executáveis gerados:

```sh
make clean
```

## Uso do programa

O programa recebe operações pela entrada padrão. As operações de inclusão e remoção não produzem saída.

| Operação | Descrição |
| --- | --- |
| `INC N` | Adiciona uma ocorrência de N. |
| `REM N` | Remove uma ocorrência de N, caso esteja presente. |
| `SUC N` | Retorna o menor elemento estritamente maior que N ou `inf`, caso não exista. |
| `PRE N` | Retorna o maior elemento estritamente menor que N ou `-inf`, caso não exista. |
| `IMP` | Imprime os elementos em ordem crescente, incluindo suas repetições. |

### Exemplo de entrada

```text
INC 10
INC 10
INC 20
REM 10
SUC 10
PRE 20
IMP
```

### Saída correspondente

```text
SUC 10
20
PRE 20
10
IMP
10, 20
```

Quando a árvore está vazia, a operação `IMP` imprime uma linha em branco após o comando.

## Organização do projeto

```text
.
├── .gitignore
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
    ├── oficiais/
    │   ├── teste01.in
    │   ├── teste01.out
    │   ├── teste02.in
    │   ├── teste02.out
    │   ├── teste03.in
    │   ├── teste03.out
    │   ├── teste04.in
    │   ├── teste04.out
    │   ├── teste05.in
    │   ├── teste05.out
    │   ├── teste06.in
    │   ├── teste06.out
    │   ├── teste07.in
    │   ├── teste07.out
    │   ├── teste08.in
    │   └── teste08.out
    ├── test_hash_function.cpp
    ├── test_hash_table.cpp
    └── test_van_emde_boas.cpp
```

## Descrição das estruturas e funções

### HashFunction

Arquivos:

- `src/core/HashFunction.hpp`
- `src/core/HashFunction.cpp`

Implementa a função de dispersão por tabulação simples (Simple Tabulation Hashing).

A estrutura utiliza quatro tabelas de 256 valores de 32 bits. Cada byte da chave é utilizado como índice em uma das tabelas, e o resultado da função hash é obtido pela combinação dos quatro valores por XOR.

As tabelas são estáticas e compartilhadas entre as instâncias da tabela de dispersão.

Funções:

- `initializeTables()`: inicializa as quatro tabelas com valores aleatórios.
- `hash(key)`: divide a chave em quatro bytes e calcula seu valor de dispersão.

### HashTable

Arquivo:

- `src/core/HashTable.hpp`

Implementa uma tabela de dispersão genérica utilizando endereçamento aberto e sondagem linear.

Cada entrada contém uma chave de 32 bits e um valor do tipo definido pelo template. As posições são armazenadas em um vetor de entradas opcionais.

A capacidade inicial da tabela é de oito posições.

Quando uma inserção ultrapassa 50% da capacidade, a tabela dobra de tamanho. Quando a ocupação após uma remoção chega a 12,5% ou menos, a capacidade é reduzida pela metade, respeitando o tamanho mínimo.

Funções:

- `HashTable()`: inicializa a tabela com sua capacidade mínima.
- `hashIndex(key)`: calcula a posição inicial de uma chave.
- `nextPosition(index)`: retorna a próxima posição da sondagem circular.
- `findPosition(key)`: procura a posição de uma chave ou uma posição disponível para inserção.
- `resize(newCapacity)`: altera a capacidade da tabela e reorganiza as entradas existentes.
- `distance(start, end)`: calcula a distância circular entre duas posições.
- `repairCluster(emptyPosition)`: reorganiza as entradas após uma remoção, preservando a sequência de sondagem.
- `find(key)`: retorna um ponteiro para o valor associado à chave, caso exista.
- `contains(key)`: verifica se uma chave está presente.
- `insert(key, value)`: insere uma nova entrada e aumenta a capacidade quando necessário.
- `remove(key)`: remove uma entrada, reorganiza as posições e reduz a capacidade quando necessário.
- `size()`: retorna a quantidade de entradas armazenadas.
- `capacity()`: retorna a capacidade atual da tabela.
- `empty()`: verifica se a tabela está vazia.

### VanEmdeBoas

Arquivos:

- `src/core/VanEmdeBoas.hpp`
- `src/core/VanEmdeBoas.cpp`

Implementa a estrutura recursiva van Emde Boas.

Cada nó mantém a quantidade de bits do seu universo, os valores mínimo e máximo e ponteiros para a tabela de clusters e o resumo dos clusters existentes. Esses ponteiros permanecem nulos enquanto as respectivas estruturas não são necessárias.

O mínimo é armazenado separadamente dos clusters. As demais chaves são divididas em partes alta e baixa, utilizadas para localizar o cluster e a posição da chave dentro dele.

Os clusters são armazenados utilizando `unique_ptr<HashTable<NodePtr>>`. A tabela é alocada somente quando o primeiro cluster é necessário. Os ponteiros inteligentes `unique_ptr` permitem a liberação automática dos nós removidos e da própria tabela quando fica vazia.

A estrutura utiliza `optional` para representar a ausência de um valor, sem reservar uma chave específica do universo de 32 bits.

Na raiz, `unique_ptr<HashTable<uint64_t>> occurrences` associa cada chave à sua quantidade de ocorrências. Essa tabela é alocada na primeira inclusão, redimensionada conforme a ocupação e liberada quando a última chave é removida. Os demais nós não alocam essa tabela.

Funções:

- `VanEmdeBoas(bits, root)`: inicializa um nó com a largura do universo e indica se ele corresponde à raiz.
- `high(key)`: obtém a parte alta da chave, utilizada como índice do cluster.
- `low(key)`: obtém a parte baixa da chave.
- `index(highPart, lowPart)`: reconstrói uma chave a partir das partes alta e baixa.
- `validKey(key)`: verifica se a chave pertence ao universo do nó.
- `empty()`: verifica se a árvore está vazia.
- `getMin()`: retorna o menor elemento armazenado.
- `getMax()`: retorna o maior elemento armazenado.
- `insertEmpty(key)`: inicializa o mínimo e o máximo de um nó vazio.
- `insertDistinct(key)`: realiza a inserção recursiva de uma chave distinta.
- `insert(key)`: adiciona uma ocorrência e insere a chave na árvore quando necessário.
- `contains(key)`: verifica se uma chave está presente na árvore.
- `successor(key)`: retorna o menor elemento estritamente maior que a chave consultada.
- `predecessor(key)`: retorna o maior elemento estritamente menor que a chave consultada.
- `removeDistinct(key)`: remove recursivamente uma chave distinta, atualizando o mínimo, o máximo e os clusters.
- `remove(key)`: remove uma ocorrência e retira a chave da árvore quando sua contagem chega a zero.
- `multiplicity(key)`: retorna a quantidade de ocorrências de uma chave.

### Programa principal

Arquivo:

- `src/main.cpp`

A função `main()` realiza a leitura dos comandos, valida as chaves recebidas, chama as operações da árvore e formata as saídas.

A impressão ordenada é realizada a partir do menor elemento da árvore, utilizando sucessivas chamadas de `successor()`. Cada chave é impressa conforme sua quantidade de ocorrências.

## Estratégia de implementação

A árvore utiliza uma representação esparsa, evitando a alocação antecipada de todos os clusters possíveis do universo.

Durante a inclusão de uma chave distinta, sua parte alta identifica o cluster correspondente. Caso o cluster ainda não exista, ele é criado e seu índice é inserido no resumo.

Na remoção do menor elemento, quando existem outras chaves, o menor elemento dos clusters é promovido para ocupar a posição de mínimo da árvore.

Quando um cluster fica vazio, sua entrada é removida da tabela de dispersão e do resumo. Caso o resumo também fique vazio, tanto ele quanto a tabela de clusters são liberados por meio de `reset()`.

As chaves repetidas são controladas por suas contagens na raiz. Dessa forma, uma nova ocorrência de uma chave existente não exige outra inserção na estrutura recursiva.

A remoção de uma ocorrência também não altera a estrutura recursiva enquanto existirem outras ocorrências da mesma chave. Quando a contagem chega a zero, a entrada correspondente é removida da tabela de ocorrências, que pode reduzir sua capacidade ou ser liberada por completo.

## Complexidade

Considere:

- `w`: quantidade de bits das chaves, sendo w = 32 neste trabalho.
- `n`: quantidade de chaves distintas armazenadas.
- `m`: quantidade total de ocorrências armazenadas.

### Complexidade de tempo

A cada nível da árvore, a chave é dividida em partes com aproximadamente metade da quantidade de bits do nível anterior.

Considerando o universo de 32 bits, a decomposição segue a sequência:

```text
32 -> 16 -> 8 -> 4 -> 2 -> 1
```

Como a largura do universo diminui aproximadamente pela metade a cada chamada recursiva, a profundidade da árvore é O(log w).

A tabela de dispersão utiliza Simple Tabulation Hashing e mantém sua ocupação limitada por meio do redimensionamento. A busca tem custo esperado O(1), e inserções e remoções têm custo esperado amortizado O(1), incluindo os redimensionamentos. Em cada nível da árvore, a inserção ou remoção recorre a um cluster ou ao resumo; quando ambos são acessados, uma das operações recursivas atua sobre um nó vazio ou unitário e tem custo constante, desconsiderando o custo amortizado das tabelas. As buscas de sucessor e predecessor seguem apenas um ramo recursivo por nível.

| Operação | Complexidade esperada |
| --- | --- |
| `getMin` | O(1) |
| `getMax` | O(1) |
| `empty` | O(1) |
| `contains` | O(log w) |
| `insert` | O(log w) amortizado |
| `remove` | O(log w) amortizado |
| `successor` | O(log w) |
| `predecessor` | O(log w) |
| `multiplicity` | O(1) esperado na raiz |
| `IMP` | O(n log w + m) |

A atualização da contagem de uma chave repetida possui custo esperado O(1), pois não exige alteração na árvore recursiva.

A impressão percorre as chaves distintas em ordem crescente utilizando a operação de sucessor e imprime cada ocorrência armazenada.

### Complexidade de espaço

A representação esparsa cria clusters, resumos e tabelas de dispersão somente quando necessário e libera essas estruturas quando ficam vazias.

Em um nó com k entradas na tabela de clusters, sua capacidade é O(k + 1), devido ao crescimento e à redução por fatores de dois e aos limites de ocupação. Cada nó possui apenas uma quantidade constante de atributos além das estruturas auxiliares.

Para justificar o limite espacial, considere um nó que representa q chaves distintas. Seu mínimo fica fora dos clusters; assim, a soma das quantidades de chaves nos clusters é q - 1. Se existem k clusters não vazios, o resumo representa k índices, com k <= q - 1. Portanto, a soma das quantidades representadas nos filhos (clusters e resumo) é no máximo 2(q - 1). Em cada nível recursivo, a quantidade total de chaves representadas é limitada por um fator dois em relação ao nível anterior.

Como o universo deste trabalho é fixo em 32 bits, existem no máximo seis níveis (32, 16, 8, 4, 2 e 1). Logo, a soma das quantidades representadas nesses níveis é O(n), e o número de nós e a capacidade total das tabelas também são O(n), para n >= 1.

A tabela de ocorrências na raiz armazena uma entrada por chave distinta, com um contador de 64 bits. Sua capacidade acompanha a quantidade atual de entradas e a tabela é liberada quando fica vazia. Portanto, as repetições não aumentam o espaço proporcionalmente a m.

Considerando o universo fixo de 32 bits, o espaço total da estrutura é O(n + 1), incluindo a raiz vazia e as tabelas compartilhadas da função hash. Para n >= 1, esse limite corresponde a O(n). Esta justificativa utiliza a largura fixa das chaves e não estabelece um limite O(n) uniforme para universos de largura arbitrária.

## Testes

Os oito testes fornecidos pelo professor estão armazenados em:

```text
tests/oficiais/
```

Os testes oficiais podem ser executados com:

```bash
make test
```

O alvo compara a saída do programa com os arquivos `.out` utilizando `diff`.

Para executar um teste oficial individualmente e visualizar sua saída:

```bash
./programa < tests/oficiais/teste01.in
```

Também foram adicionados três arquivos de testes unitários para verificar a função de dispersão, a tabela hash e as operações da árvore van Emde Boas.

Os testes unitários podem ser executados com:

```bash
make unit-test
```