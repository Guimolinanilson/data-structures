# Help Desk in C

**Data Structures · Computer Engineering · Federal University of Santa Maria (UFSM), Brazil**

[Leia em português](README.pt-BR.md) · [Source code](src/main.c) · [Build and run](#build-and-run)

A support ticket needs an HDMI cable. The cable is out of stock. Should the ticket block the queue, lose its place, or get another chance when the cable arrives?

I built this terminal application in C to explore how data structures shape those decisions. It tracks requests from intake to resolution, assigns work to technicians and checks inventory before a ticket can move forward. The menus are in Portuguese.

## Why priority 101?

New tickets use a priority scale of 0 to 100. A technician takes the highest-priority ticket first and falls back to the regular queue when there are no urgent tickets. If a part is missing, the system suspends the ticket. Restocking triggers a review of the suspended list. Eligible tickets return to the max-heap with priority **101**, ahead of all new tickets in the usual range.

```mermaid
flowchart TD
    A[New ticket] -->|0 to 49| F[FIFO queue]
    A -->|50 to 100| H[Max-heap]
    H -->|First choice| P{Parts available?}
    F -->|When heap is empty| P
    P -->|No| S[Suspended list]
    S -->|Restocked and eligible, priority 101| H
    P -->|Yes| T[Deduct stock and assign to technician]
    T -->|Close by ticket ID| C[Closed ticket history]
```

A restock makes a ticket eligible for another attempt. The system only deducts the part when a technician takes the ticket. If two tickets need the last cable, the second can be suspended again.

## Follow one ticket

The sample inventory starts with **zero HDMI cables** (item `102`). Technician IDs are `10`, `20` and `30`.

| Step | Action in the terminal | What happens |
| --- | --- | --- |
| 1 | Open ticket `41` with priority `20` and item `102`. | The FIFO queue receives the ticket. |
| 2 | As technician `10`, take the next ticket. | The stock check fails. Ticket `41` moves to the suspended list. |
| 3 | Open ticket `42` with priority `90` and item `100` (a mouse). | The heap now contains ticket `42`. |
| 4 | Add one unit of item `102` in the inventory menu. | Ticket `41` returns with priority `101`. |
| 5 | Take the next ticket as technician `10`. | Ticket `41` comes before `42`. The system deducts the cable and records the assignment. |
| 6 | Close ticket `41` by ID and view the history. | The ticket leaves the technician's active list and appears in the shared history. |

## How the code fits together

| Module | Role in the application |
| --- | --- |
| [FIFO queue](src/FIFO.c) | Keeps regular tickets in arrival order using head and tail pointers. |
| [Binary max-heap](src/fila_prioridade_maxima.c) | Selects the highest priority among urgent and reactivated tickets. |
| [Doubly linked list](src/LISTA_DUPLA.c) | Stores suspended tickets, each technician's active work and the shared history in separate lists. |
| [Stack](src/PILHA.c) | Tracks menu navigation. Returning to a previous screen pops the current one. |
| [Technician search tree](src/bst_tec.c) | Looks up a technician by ID and returns their active list. |
| [Inventory search tree](src/bst_estoque.c) | Looks up parts by item code and updates quantities. |

[main.c](src/main.c) coordinates the workflow. [tipos.h](src/tipos.h) defines the shared `Chamado` record. Each structure that stores tickets copies the item codes and quantities into its own arrays.

## Build and run

From the repository root, use a C11 compiler such as GCC.

```sh
gcc -std=c11 src/main.c src/FIFO.c src/fila_prioridade_maxima.c src/LISTA_DUPLA.c src/PILHA.c src/bst_tec.c src/bst_estoque.c -o helpdesk
```

Run `./helpdesk` on Linux or macOS, or `.\helpdesk.exe` in Windows PowerShell.

## Scope

This is an in-memory coursework project. Each session starts with the sample inventory and no open tickets. The interface requests one unit of one item per ticket. The heap has 50 slots and equal priorities have no guaranteed arrival order. The program assumes valid input and short text fields. Use fictional data for demonstrations.
