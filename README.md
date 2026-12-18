# Playlist Circular

Aplicação de terminal em C11 desenvolvida como trabalho de estruturas de dados. O programa usa uma lista duplamente encadeada circular para navegar pela playlist e um deque dinâmico para manter o histórico das cinco últimas reproduções simuladas.

## Compilação e execução

Com o GCC disponível no PATH, abra a pasta do projeto no VS Code. No terminal integrado do Windows, execute os comandos abaixo, um por vez.

```powershell
gcc -std=c11 -Wall -Wextra -pedantic main.c -o playlist.exe
.\playlist.exe
```

O programa usa apenas a biblioteca padrão de C. Ao iniciar, carrega seis faixas de exemplo, seleciona a primeira e apresenta o menu com o histórico vazio.

## Opções do menu

Digite o número da opção e pressione Enter.

| Opção | Ação |
| --- | --- |
| `1` | Simular a reprodução da faixa selecionada. |
| `2` | Avançar para a próxima faixa e reproduzi-la. |
| `3` | Voltar para a faixa anterior e reproduzi-la. |
| `4` | Listar as faixas. O símbolo `>` marca a faixa selecionada. |
| `5` | Exibir o histórico da reprodução mais recente para a mais antiga. |
| `6` | Adicionar uma faixa com título e artista. |
| `7` | Buscar por parte do título, respeitando maiúsculas e minúsculas. |
| `8` | Remover uma faixa pelo código numérico exibido na listagem. Digite o código sem `#`. |
| `0` | Encerrar o programa. |

## Estruturas de dados

- **Playlist circular.** O ponteiro `next` do último nó aponta para o primeiro, e o `prev` do primeiro aponta para o último. Inserir no fim e navegar entre faixas são operações O(1). A busca percorre a lista em O(n), em que n é o número de faixas. A remoção por código inclui essa busca e, após encontrar o nó, ajusta os ponteiros vizinhos em O(1).
- **Deque de histórico.** Cada reprodução insere uma cópia dos dados da faixa no início. Quando o tamanho ultrapassa cinco entradas, a mais antiga sai pelo fim. O registro de uma reprodução é O(1). Repetições geram entradas separadas, e remover uma faixa da playlist preserva as reproduções já registradas.

As duas estruturas alocam seus nós dinamicamente. Os dados ficam em memória durante a execução, e os nós são liberados no encerramento.

## Roteiro de demonstração

1. Inicie o programa e escolha `3`. A seleção passa da faixa `#1` para a `#6`.
2. Escolha `2`. A seleção volta da faixa `#6` para a `#1`.
3. Escolha `2` mais quatro vezes e então acesse `5`. O histórico deve mostrar as faixas `#5`, `#4`, `#3`, `#2` e `#1`, nessa ordem. A reprodução da faixa `#6` já saiu do deque.

## Organização do código

| Arquivo | Responsabilidade |
| --- | --- |
| [main.c](main.c) | Menu, leitura de dados, busca por título e fluxo de execução. |
| [playlist.h](playlist.h) | Lista circular, inserção, busca por código e remoção. |
| [deque.h](deque.h) | Deque dinâmico, operações nas extremidades e controle do histórico. |
| [node.h](node.h) | Tipos `Musica` e `Node` e alocação dos nós. |
| [globals.h](globals.h) | Tamanho dos campos de texto e limite do histórico. |
