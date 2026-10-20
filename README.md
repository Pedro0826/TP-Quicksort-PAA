# TP – Estudo Comparativo de Versões do Quicksort

Trabalho prático de **Projeto e Análise de Algoritmos**.
Autores: *Cauã Armani Diniz* e *Pedro Vitor Martins Caiafa Andrade*.

O programa implementa, em C, três versões do Quicksort, executa-as sobre
diferentes tipos de entrada e mede **tempo**, **comparações** e **trocas/movimentações**
(sempre a média de 5 execuções), verificando automaticamente se o vetor saiu ordenado.

| Versão | Pivô | Insertion Sort em subvetores pequenos? |
|---|---|---|
| (a) Quicksort **tradicional** | último elemento | não |
| (b) Quicksort **híbrido** | último elemento | sim (se tamanho < M) |
| (c) Quicksort **híbrido + mediana de três** | mediana entre primeiro, central e último | sim (se tamanho < M) |

---

## 1. Como compilar e executar

Requisitos: `gcc` e `make` (em Ubuntu/Debian: `sudo apt install build-essential`).
O código usa `clock_gettime`, então funciona em Linux/macOS/WSL (no Windows puro, use o WSL).

```bash
make            # compila e gera o executável ./quicksort
./quicksort     # abre o menu
make clean      # apaga objetos, executável e resultados.csv
```

### Menu

```
1) Quicksort tradicional
2) Quicksort híbrido
3) Quicksort híbrido + mediana de três
4) Comparar as três versões (mesma entrada)
5) Calibrar M
6) Definir M manualmente
7) Bateria completa (gera resultados.csv)
0) Sair
```

- **1, 2, 3**: pedem o perfil da entrada e o tamanho *n*, e executam só aquela versão.
- **4**: executa as três versões **sobre o mesmo vetor**, lado a lado.
- **5**: descobre qual valor de M deixa o híbrido mais rápido (ver seção 5).
- **6**: define o M manualmente (padrão: 20).
- **7**: roda todos os perfis × todos os tamanhos × as três versões e grava o
  arquivo `resultados.csv`, usado para montar as tabelas e os gráficos do artigo.

### Roteiro para reproduzir os resultados do artigo

1. `make && ./quicksort`
2. Opção **5** (algumas vezes) e adote o M que vencer de forma consistente.
3. Opção **7**. Gera `resultados.csv` com todos os dados.
4. Tabelas e gráficos do artigo são construídos a partir desse CSV.

Como as sementes dos geradores são fixas, **os vetores de entrada são sempre os mesmos**.
Contagens de comparações e trocas são, portanto, idênticas a cada execução; só o tempo
varia um pouco de uma máquina/execução para outra.

---

## 2. Estrutura do projeto

```
.
├── Makefile
├── README.md
└── src/
    ├── main.c                    menu e interface com o usuário
    ├── quicksort_tradicional.h/.c    versão (a)
    ├── quicksort_hibrido.h/.c        versão (b)
    ├── quicksort_mediana3.h/.c       versão (c)
    ├── insertion_sort.h/.c       Insertion Sort (usado pelas versões híbridas)
    ├── particao.h/.c             partição de Lomuto (usada pelas três versões)
    ├── metricas.h/.c             contadores de comparações e trocas
    ├── gerador.h/.c              geração das massas de teste
    └── experimento.h/.c          repetições, média, cronômetro e validação
```

Cada algoritmo tem seu próprio par `.h`/`.c`. O arquivo `.h` é a "vitrine" (o que o
módulo oferece para os outros); o `.c` é a implementação. O `Makefile` compila todos os
`.c` de `src/` e os junta no executável `quicksort`.

### O que cada arquivo faz

**`quicksort_tradicional.c`** – Versão (a). A função `qs(a, lo, hi)` é recursiva:
se o subvetor tem 0 ou 1 elemento, para; senão, chama `particiona`, que devolve a
posição final `p` do pivô, e se chama para a parte esquerda (`lo..p-1`) e a direita
(`p+1..hi`). A função pública `quicksort_tradicional(a, n)` apenas inicia a recursão em `0..n-1`.

**`quicksort_hibrido.c`** – Versão (b). Igual à tradicional, com uma checagem a mais:
se `hi - lo + 1 < m` (subvetor com **menos de M** elementos), chama `insertion_sort`
e **não** continua dividindo. O pivô é o mesmo da versão (a), de propósito: assim a
única diferença entre (a) e (b) é o Insertion Sort, o que torna a comparação controlada.

**`quicksort_mediana3.c`** – Versão (c). Igual ao híbrido, mas antes de particionar chama
`mediana_de_tres`, que escolhe o pivô como a mediana de `a[lo]`, `a[meio]` e `a[hi]`.
Ela ordena esses três elementos com 3 comparações e, por fim, troca a mediana
(que ficou em `a[meio]`) com `a[hi]`, porque a partição espera o pivô na última posição.
Por isso, mesmo em vetor já ordenado, essa versão registra algumas trocas (1 por partição).

**`particao.c`** – Partição de **Lomuto**, compartilhada pelas três versões.
O pivô é `a[hi]`. O índice `i` marca o fim da região de elementos menores que o pivô;
`j` percorre o subvetor e, quando `a[j] < pivo`, o elemento vai para essa região.
No fim, o pivô é colocado em `i+1` (sua posição definitiva) e essa posição é devolvida.
Cada `a[j] < pivo` conta 1 comparação.

**`insertion_sort.c`** – Ordena `a[lo..hi]` pegando cada elemento (`chave`) e deslocando
para a direita os maiores que ele até achar o lugar. Cada `a[j] > chave` conta 1
comparação; cada deslocamento `a[j+1] = a[j]` conta 1 movimentação.

**`metricas.c` / `metricas.h`** – Guarda os contadores globais `g_comparacoes` e
`g_trocas`, a função `metricas_zerar()` e a função `troca(a, i, j)` (troca dois elementos
e soma 1 em `g_trocas`). Todos os algoritmos usam os mesmos contadores,
garantindo a mesma convenção de contagem.

**`gerador.c`** – Gera os vetores de teste a partir de um **perfil** e de uma **semente**.
Usa o gerador pseudoaleatório *xorshift64*, escrito à mão, para que a mesma semente produza o
**mesmo vetor em qualquer máquina e compilador** (o `rand()` do C não garante isso).

**`experimento.c`** – O "laboratório". A função `executar(versao, orig, n, m)` roda a
versão escolhida `REPETICOES` (= 5) vezes e devolve as médias (struct `Resultado`).
A cada repetição ela:
1. copia o vetor original para um vetor de trabalho (**fora** do cronômetro);
2. zera os contadores;
3. mede o tempo só da ordenação, com `clock_gettime(CLOCK_MONOTONIC)`;
4. confere se o vetor está ordenado **e** se a soma dos elementos continua a mesma
   (garante que nenhum elemento foi perdido ou duplicado) — também fora do cronômetro.
O campo `ok` só vale 1 se **as 5 execuções** ordenaram corretamente.

**`main.c`** – Só interface: lê opções do usuário, chama o gerador e o experimento e
imprime as tabelas. Aqui ficam também a calibração do M e a bateria completa.

---

## 3. Convenções de medição (importante para o artigo)

- **Comparação**: toda comparação entre **dois elementos do vetor**
  (`a[j] < pivo`, `a[j] > chave`, e as 3 comparações da mediana de três).
  Comparações de índices de laço (`i < n`) **não** contam.
- **Troca/movimentação**: cada troca de dois elementos conta **1**; cada deslocamento do
  Insertion Sort (`a[j+1] = a[j]`) também conta **1**. Isso equivale a uma troca na versão do
  Insertion Sort baseada em trocas. Trocas de um elemento com ele mesmo (`i == j`) são evitadas e **não** contam.
- **Tempo**: média de 5 execuções, em milissegundos, medindo **apenas** a ordenação
  (sem geração dos dados, cópia do vetor, validação ou impressão).
- Os contadores ficam ligados durante o cronômetro. O custo é pequeno e igual nas
  três versões, mas deve ser mencionado como limitação.

---

## 4. Perfis de entrada (massas de teste)

| # | Perfil | Como é gerado |
|---|---|---|
| 1 | Aleatório | valores pseudoaleatórios entre 0 e 999 999 |
| 2 | Ordenado | 0, 1, 2, … n-1 |
| 3 | Inverso | n, n-1, … 1 |
| 4 | Muitos repetidos | apenas 10 valores distintos (0 a 9) |
| 5 | Pior caso do tradicional | crescente (ver abaixo) |

**Por que o perfil 5 é o pior caso do tradicional?** Como o pivô é sempre o **último**
elemento, num vetor crescente ele é o **maior**. A partição fica totalmente desequilibrada
(`n-1` elementos de um lado e `0` do outro), a recursão tem profundidade ≈ n e o número
de comparações é ≈ n²/2 (para n = 50 000, cerca de 1,25 bilhão). Com a mediana de três, o pivô
passa a ser o elemento do meio e a partição fica equilibrada.

Observação: com esse pivô, os perfis 2 (ordenado) e 5 (pior caso) são o **mesmo vetor**.

Tamanhos usados na bateria completa: **1 000, 5 000, 10 000 e 50 000**
(nas opções 1 a 4 você digita o tamanho que quiser).

---

## 5. O valor M e a calibração

**M** é o tamanho de corte do híbrido: subvetores com **menos de M elementos** são
ordenados por Insertion Sort em vez de continuar o Quicksort. Em pedaços pequenos o
Insertion Sort é mais rápido, porque evita o custo de partições e chamadas recursivas.

A opção **5 (Calibrar M)**:
- gera vetores **aleatórios** de 20 000, 100 000 e 300 000 elementos, com semente própria
  (diferentes dos tamanhos e da semente dos testes finais, para não escolher M com base nos
  mesmos testes da comparação);
- testa M ∈ {5, 10, 20, 30, 50} no híbrido e no híbrido com mediana de três (média de 5 execuções);
- mostra a tabela e sugere o M com a **menor soma de tempos do híbrido**; você escolhe se adota.

As diferenças entre os valores de M costumam ser pequenas e podem variar entre rodadas.
Recomenda-se rodar a calibração mais de uma vez antes de fixar o M.

---

## 6. Arquivo `resultados.csv`

Gerado pela opção 7. Colunas:

| Coluna | Significado |
|---|---|
| `perfil` | tipo de entrada |
| `n` | tamanho do vetor |
| `versao` | Tradicional, Hibrido ou Hibrido+Med3 |
| `M` | valor de M usado (só tem efeito nas versões híbridas) |
| `tempo_ms` | tempo médio de 5 execuções, em ms |
| `comparacoes` | média de comparações entre elementos |
| `trocas` | média de trocas/movimentações |
| `ordenado` | 1 se todas as execuções ordenaram corretamente, 0 se houve falha |

---

## 7. Limitações e avisos

- **Pior caso e pilha**: no perfil 5 a recursão chega a ~n níveis. Para n = 50 000 funciona,
  mas tamanhos muito maiores (acima de ~100 mil) podem estourar a pilha do sistema.
  Se ocorrer, registre o fato e repita com tamanho menor.
- **Tempo do pior caso**: n = 50 000 leva cerca de 1 s por execução (5 execuções por versão).
- **Ruído**: tempos muito curtos (frações de milissegundo) são instáveis; prefira
  interpretar os tamanhos maiores e use as contagens de comparações/trocas como apoio.
- Os resultados dependem da máquina; informe no artigo processador, memória,
  sistema operacional, versão do `gcc` e as flags (`-O2 -Wall -Wextra`).

Para anotar o ambiente:

```bash
lscpu | grep "Model name"
free -h | head -2
lsb_release -d
gcc --version | head -1
```
