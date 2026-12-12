# Union-Find (Conjuntos Disjuntos)

Projeto Final — Estrutura de Dados I (2026.2) · Terceira avaliação · Prof. Daniel Faustino Lacerda de Souza

## Identificação

| | |
|---|---|
| **Nome** | RIchell Wedsonn Antas Liandro |
| **Matrícula** | 20240009080 |
| **Algoritmo escolhido** | Union-Find (conjuntos disjuntos), com união por tamanho e compressão de caminho |

O programa cria `N` elementos (numerados de `0` a `N-1`), cada um começando em seu próprio grupo. Em seguida, lê comandos para unir grupos, verificar se dois elementos estão no mesmo grupo, encontrar a raiz de um elemento e mostrar o estado interno da estrutura.

## Como compilar

```bash
gcc -std=c11 -Wall -Wextra -pedantic -O2 -o uf main.c uf.c
```

Alternativa: `make` (usa o `Makefile` do projeto). No Windows (MinGW), o executável gerado é `uf.exe`.

## Como executar

```bash
./uf
```

O programa é interativo: ele pede `N` e depois fica aguardando comandos, um por vez, até receber `s` (ou o fim da entrada).

Também é possível executar com uma entrada pronta, gravada em arquivo de texto:

```bash
./uf < entrada.txt
```

No Windows: `uf.exe < entrada.txt`.

## Formato da entrada

A entrada é uma sequência de palavras separadas por espaços ou quebras de linha. A primeira linha tem o valor de `N`; as seguintes têm um comando por linha.

```text
N
comando
comando
...
s
```

- `N`: quantidade de elementos (inteiro maior ou igual a 1). Os elementos são numerados de `0` a `N-1`.
- Cada comando é uma letra, seguida dos argumentos que ele precisa (inteiros entre `0` e `N-1`):

| Comando | O que faz | Função do TAD |
|---|---|---|
| `u a b` | une os grupos dos elementos `a` e `b` | `uf_unir` |
| `c x y` | informa se `x` e `y` estão no mesmo grupo (`SIM` ou `NAO`) | `uf_conectados` |
| `f x` | mostra a raiz do grupo de `x` | `uf_encontrar` |
| `g` | lista todos os grupos atuais, com seus elementos | `uf_imprime_grupos` |
| `v` | mostra os vetores `pai[]` e `tam[]` (`tam[]` só vale para raízes; nos demais aparece `-`) | `uf_imprime` |
| `h` | mostra a lista de comandos | — |
| `s` | encerra o programa e mostra o número final de grupos | — |

**Entradas inválidas.**
- `N` que não seja inteiro ≥ 1: mensagem de erro em `stderr` e o programa termina com código 1.
- Elemento fora do intervalo `[0, N-1]` ou valor que não é inteiro: mensagem de erro, a linha é descartada e o programa continua aguardando comandos.
- Comando desconhecido: mensagem de erro, a linha é descartada e o programa continua.

### Exemplo de entrada

O arquivo `entrada.txt`, que já acompanha o projeto, tem o conteúdo abaixo (6 elementos: união de `0-1`, `2-3`, `1-3`, uma união redundante `0-3`, duas consultas, busca da raiz de `3`, listagem dos grupos e dos vetores):

```text
6
u 0 1
u 2 3
u 1 3
u 0 3
c 0 2
c 0 5
f 3
g
v
s
```

### Saída esperada

Comando: `./uf < entrada.txt`

```text
Digite a quantidade de elementos N (indices de 0 a N-1): 
Estrutura criada com 6 elementos (0..5) e 6 grupos.

Comandos disponiveis:
  u a b  -> une os elementos a e b (uf_unir)
  c x y  -> verifica se x e y estao conectados (uf_conectados)
  f x    -> encontra a raiz de x (uf_encontrar)
  g      -> lista os conjuntos atuais
  v      -> mostra vetores pai[] e tam[]
  h      -> mostra estes comandos
  s      -> sair do programa

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: unir(0, 1) -> uniu | grupos restantes: 5

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: unir(2, 3) -> uniu | grupos restantes: 4

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: unir(1, 3) -> uniu | grupos restantes: 3

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: unir(0, 3) -> ja estavam no mesmo grupo | grupos restantes: 3

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: conectados(0, 2) -> SIM

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: conectados(0, 5) -> NAO

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: find(3) -> raiz 0

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: Grupos (3):
  Conjunto 1 (raiz 0): {0, 1, 2, 3}
  Conjunto 2 (raiz 4): {4}
  Conjunto 3 (raiz 5): {5}

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]:       i: 0 1 2 3 4 5
    pai: 0 0 0 0 4 5
    tam: 4 - - - 1 1

O que voce quer fazer? [u a b | c x y | f x | g | v | h | s]: 
Encerrando. Grupos finais: 3
```

Como ler: as uniões `0-1` e `2-3` criam dois grupos de tamanho 2; `1-3` junta os dois (restam 3 grupos); `0-3` é redundante, pois `0` e `3` já estão no mesmo grupo, então o número de grupos não muda. Por isso `0` e `2` estão conectados, mas `0` e `5` não. No final, a raiz do grupo `{0, 1, 2, 3}` é o elemento `0`, com `tam[0] = 4`.

Digitando os comandos à mão (sem arquivo), o resultado é o mesmo; a diferença é apenas que o que você digita aparece depois de cada pergunta `O que voce quer fazer?`.

## Arquivos

| Arquivo | Conteúdo |
|---|---|
| `uf.h` | interface do TAD `UnionFind` |
| `uf.c` | implementação (vetores `pai[]` e `tam[]`, união por tamanho, compressão de caminho) |
| `main.c` | programa interativo: leitura dos comandos e saída |
| `Makefile` | `make` compila; `make clean` remove os arquivos gerados |

## Vídeo

<COLE AQUI O LINK DO VÍDEO (YouTube não listado ou Google Drive com acesso por link)>

## Origem do código

Nenhum código do repositório [exemplosed1](https://github.com/Ensino-UFPB/exemplosed1) foi reaproveitado. O TAD (`uf.h`, `uf.c`) e o programa (`main.c`) foram feitos para este trabalho, usando apenas a biblioteca padrão de C.
