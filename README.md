# Union-Find# Projeto Final — Estrutura de Dados I (2026.2)
 
## Identificação
 
| | |
|---|---|
| **Nome** | `RIchell Wedsonn Antas Liandro` |
| **Matrícula** | `20240009080` |
| **Algoritmo escolhido** | **Algoritmo 16 — Union-Find (conjuntos disjuntos)**, com união por tamanho e compressão de caminho |
 
O programa lê uma sequência de ligações entre elementos e, após cada uma, informa quantos grupos existem. Ao final, responde consultas do tipo "os elementos *a* e *b* estão ligados?".
 
## Como compilar
 
```bash
gcc -std=c11 -Wall -Wextra -pedantic -O2 -o uf main.c uf.c
```
 
Alternativa: `make` (usa o `Makefile` do projeto). No Windows (MinGW) o executável gerado é `uf.exe`.
 
## Como executar
 
```bash
./uf testes/entrada_01_sedgewick.txt        # lendo de um arquivo
./uf < testes/entrada_01_sedgewick.txt      # ou lendo da entrada padrão
```
 
Para usar uma **entrada própria**, crie um arquivo de texto no formato descrito abaixo e passe o nome dele ao programa (`./uf meu_teste.txt`). Também funciona sem argumentos: rode `./uf`, digite ou cole a entrada e encerre com `Ctrl+D` (Linux/macOS) ou `Ctrl+Z` seguido de Enter (Windows).
 
**Modo detalhado (`-v`).** `./uf -v testes/entrada_01_sedgewick.txt` mostra, a cada ligação e a cada consulta, os vetores `pai[]` e `tam[]` da floresta (`tam[]` só vale para raízes; nos demais aparece `-`). Use com `N` pequeno. Exemplo (trecho da execução acima):
 
```text
Ligacao 9: 6 e 1 -> 2 grupos
      i:  0  1  2  3  4  5  6  7  8  9
    pai:  6  2  6  4  4  6  6  2  4  4
    tam:  -  -  -  -  4  -  6  -  -  -
Ligacao 10: 1 e 0 -> 2 grupos (ja estavam ligados)
      i:  0  1  2  3  4  5  6  7  8  9
    pai:  6  6  6  4  4  6  6  2  4  4
    tam:  -  -  -  -  4  -  6  -  -  -
```
 
Na ligação 10, a busca pelo elemento 1 percorreu o caminho 1 → 2 → 6 e fez `pai[1]` apontar direto para a raiz 6 (compressão de caminho).
 
## Formato da entrada
 
```text
N M
a_1 b_1
...
a_M b_M
Q
x_1 y_1
...
x_Q y_Q
```
 
- `N`: número de elementos (inteiro ≥ 1). Os elementos são numerados de `0` a `N-1`.
- `M`: número de ligações (inteiro ≥ 0), seguido de `M` linhas `a b` com `0 ≤ a, b < N`. Cada linha liga o elemento `a` ao elemento `b`.
- `Q`: número de consultas (inteiro ≥ 0), seguido de `Q` linhas `x y` com `0 ≤ x, y < N`. Cada linha pergunta: "`x` e `y` estão ligados?".
- Os números podem ser separados por espaços ou quebras de linha. `M = 0` e `Q = 0` são permitidos, mas `Q` sempre deve aparecer.
 
**Saída.** Para cada ligação, uma linha com o número de grupos depois dela (se `a` e `b` já estavam no mesmo grupo, a linha termina com `(ja estavam ligados)` e o número de grupos não muda). Para cada consulta, `SIM` ou `NAO`. No final, o número de grupos.
 
Se a entrada for inválida (número fora do intervalo, valor que não é inteiro, dados faltando), o programa escreve uma mensagem de erro em `stderr` e termina com código 1.
 
## Exemplo
 
Arquivo `testes/entrada_01_sedgewick.txt` (10 elementos, 11 ligações, 6 consultas; as ligações são as do exemplo `tinyUF.txt` de Sedgewick e Wayne):
 
```text
10 11
4 3
3 8
6 5
9 4
2 1
8 9
5 0
7 2
6 1
1 0
6 7
6
0 7
8 9
1 6
5 3
2 9
4 4
```
 
Saída esperada (`./uf testes/entrada_01_sedgewick.txt`):
 
```text
Elementos: 10 (numerados de 0 a 9)
Grupos no inicio: 10
 
--- Ligacoes (M = 11) ---
Ligacao 1: 4 e 3 -> 9 grupos
Ligacao 2: 3 e 8 -> 8 grupos
Ligacao 3: 6 e 5 -> 7 grupos
Ligacao 4: 9 e 4 -> 6 grupos
Ligacao 5: 2 e 1 -> 5 grupos
Ligacao 6: 8 e 9 -> 5 grupos (ja estavam ligados)
Ligacao 7: 5 e 0 -> 4 grupos
Ligacao 8: 7 e 2 -> 3 grupos
Ligacao 9: 6 e 1 -> 2 grupos
Ligacao 10: 1 e 0 -> 2 grupos (ja estavam ligados)
Ligacao 11: 6 e 7 -> 2 grupos (ja estavam ligados)
 
--- Consultas (Q = 6) ---
Consulta 1: 0 e 7 estao ligados? SIM
Consulta 2: 8 e 9 estao ligados? SIM
Consulta 3: 1 e 6 estao ligados? SIM
Consulta 4: 5 e 3 estao ligados? NAO
Consulta 5: 2 e 9 estao ligados? NAO
Consulta 6: 4 e 4 estao ligados? SIM
 
Grupos ao final: 2
```
 
Como ler: depois da ligação 4 (`9 e 4`) restam 6 grupos; a ligação 6 (`8 e 9`) é redundante, pois 8 e 9 já estavam no grupo de 3 e 4, então o número de grupos continua 5. No final sobram dois grupos, `{0, 1, 2, 5, 6, 7}` e `{3, 4, 8, 9}`, e por isso `0 e 7` estão ligados e `5 e 3` não.
 
## Outros casos de teste
 
Todos ficam em `testes/`, cada `entrada_X.txt` com a saída esperada em `saida_X.txt`. Para rodar todos de uma vez: `make test` (ou `sh testes/rodar_testes.sh`).
 
| Arquivo | O que verifica | Resultado |
|---|---|---|
| `entrada_01_sedgewick.txt` | exemplo principal: união por tamanho, ligações redundantes, compressão de caminho | 2 grupos |
| `entrada_02_sem_ligacoes.txt` | `M = 0`: só `x e x` está ligado | 5 grupos |
| `entrada_03_cadeia.txt` | cadeia `0-1-2-...-7` | 1 grupo |
| `entrada_04_repetidas.txt` | autoligações (`a a`) e ligações repetidas | 3 grupos |
| `entrada_05_elemento_unico.txt` | `N = 1` | 1 grupo |
| `entrada_06_pares_e_impares.txt` | dois grupos grandes (pares e ímpares) | 2 grupos |
| `entrada_07_compressao.txt` | árvore de altura 4; use `-v` para ver as consultas comprimirem o caminho | 2 grupos |
| `entrada_08_alfa_cortes.txt` | exemplo do vídeo: 6 elementos, ligações em ordem decrescente de grau de semelhança; empate, união por tamanho, ligação redundante e compressão de caminho (use `-v`) | 2 grupos |
| `entrada_erro_01` a `06` | entradas inválidas (elemento fora do intervalo, dados faltando, valor não inteiro, `N` inválido, `Q` ausente) | mensagem de erro e código 1 |
 
## Estrutura do projeto
 
```text
.
├── README.md            este arquivo
├── Makefile             make | make test | make clean
├── uf.h                 interface do TAD UnionFind
├── uf.c                 implementação (união por tamanho + compressão de caminho)
├── main.c               leitura da entrada, ligações, consultas e saída
└── testes/              entradas, saídas esperadas e script de testes
```
 
## Vídeo
 
`<<< PREENCHER: link do vídeo (YouTube não listado ou Google Drive com acesso por link) >>>`
 
## Referências e origem do código
 
- Sedgewick e Wayne, *Algorithms*, 4ª ed., seção 1.5 (Union-Find).
- cp-algorithms, *Disjoint Set Union*: <https://cp-algorithms.com/data_structures/disjoint_set_union.html>.
- Nenhum código do repositório `exemplosed1` foi reaproveitado. O TAD (`uf.h`, `uf.c`) e o programa (`main.c`) foram feitos para este trabalho, usando apenas a biblioteca padrão de C.
 
