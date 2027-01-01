# Sistema de Help Desk em C

**Estruturas de Dados · Engenharia de Computação · Universidade Federal de Santa Maria (UFSM)**

[English version](README.md) · [Código-fonte](src/main.c) · [Compilação](#como-compilar)

Um técnico pega um chamado e descobre que falta um cabo HDMI. Se o chamado voltar para o fim da fila, quem já esperou pela peça vai ter que esperar de novo pelo atendimento. Como dar preferência a esse pedido assim que o cabo chegar?

Desenvolvi este sistema em C para aplicar estruturas de dados ao atendimento de suporte técnico. O programa roda no terminal e acompanha os chamados desde a abertura até o encerramento.

## Por que existe a prioridade 101?

Na abertura, o usuário informa uma prioridade de 0 a 100. Os chamados de 0 a 49 seguem a ordem de chegada. Os demais entram em um heap máximo, que entrega primeiro o chamado de maior prioridade. O técnico só retira um chamado da fila comum quando o heap está vazio.

Se faltar material, o sistema suspende o chamado. A cada reposição, ele percorre a lista de suspensos e consulta o estoque. Os chamados que já têm material disponível voltam ao heap com prioridade **101**. Assim, passam à frente de qualquer novo pedido dentro da faixa prevista.

```mermaid
flowchart TD
    A[Novo chamado] -->|0 a 49| F[Fila FIFO]
    A -->|50 a 100| H[Heap máximo]
    H -->|Primeira escolha| P{Há material disponível?}
    F -->|Se o heap estiver vazio| P
    P -->|Não| S[Lista de suspensos]
    S -->|Reposição suficiente, prioridade 101| H
    P -->|Sim| T[Baixa no estoque e atribuição ao técnico]
    T -->|Encerramento por ID| C[Histórico geral]
```

O sistema só desconta a peça quando o técnico assume o chamado. Se dois pedidos dependerem do último cabo, ambos podem voltar ao heap e um deles pode ficar suspenso novamente.

## Acompanhe um chamado

O programa começa com três técnicos, de IDs `10`, `20` e `30`. O estoque inicial tem dez mouses, cinco teclados e nenhum cabo HDMI.

| Passo | Ação no menu | Resultado esperado |
| --- | --- | --- |
| 1 | Abra o chamado `41` com prioridade `20` e item `102` (cabo HDMI). | O chamado entra na fila FIFO. |
| 2 | No painel do técnico `10`, pegue um novo chamado. | O sistema suspende o chamado `41` por falta de cabo. |
| 3 | Abra o chamado `42` com prioridade `90` e item `100` (mouse). | O chamado `42` entra no heap. |
| 4 | Na gestão de estoque, adicione uma unidade do item `102`. | O chamado `41` volta ao heap com prioridade `101`. |
| 5 | Com o técnico `10`, pegue o próximo chamado. | O chamado `41` sai antes do `42`. O sistema desconta o cabo do estoque. |
| 6 | Finalize o chamado `41` pelo ID e consulte o histórico geral. | O chamado sai da lista do técnico e aparece no histórico. |

## Onde entra cada estrutura

| Módulo | Função |
| --- | --- |
| [Fila FIFO](src/FIFO.c) | Mantém os chamados comuns em ordem de chegada com ponteiros para o início e o fim. |
| [Heap máximo](src/fila_prioridade_maxima.c) | Seleciona o chamado de maior prioridade entre urgentes e reativados. |
| [Lista duplamente encadeada](src/LISTA_DUPLA.c) | Mantém listas separadas para suspensos, atendimentos de cada técnico e histórico geral. |
| [Pilha](src/PILHA.c) | Guarda as telas visitadas. Ao voltar, o programa remove a tela atual do topo. |
| [Árvore binária de busca de técnicos](src/bst_tec.c) | Associa o registro de cada técnico à sua lista de chamados ativos. |
| [Árvore binária de busca de estoque](src/bst_estoque.c) | Localiza itens pelo código e atualiza as quantidades disponíveis. |

O arquivo [main.c](src/main.c) coordena as operações. O cabeçalho [tipos.h](src/tipos.h) define o registro `Chamado`. A fila, o heap e as listas criam cópias próprias dos vetores de códigos e quantidades ao receber um chamado.

## Como compilar

Na raiz do repositório, com o GCC instalado, execute o comando abaixo.

```sh
gcc -std=c11 src/main.c src/FIFO.c src/fila_prioridade_maxima.c src/LISTA_DUPLA.c src/PILHA.c src/bst_tec.c src/bst_estoque.c -o helpdesk
```

Para abrir o programa, use `.\helpdesk.exe` no PowerShell do Windows ou `./helpdesk` no Linux e no macOS.

## Escopo da versão acadêmica

Os dados ficam em memória durante a sessão. A interface solicita uma unidade de um item por chamado. O heap comporta 50 chamados e a ordem de saída em caso de empate pode variar. O programa pressupõe entradas válidas e textos curtos. Use dados fictícios nas demonstrações.
