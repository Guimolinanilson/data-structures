#ifndef PILHA_H
#define PILHA_H

typedef enum {
    TELA_PRINCIPAL = 0,
    TELA_ABERTURA = 1,
    TELA_ATENDIMENTO = 2,
    TELA_ESTOQUE = 3,
    TELA_CANCELAMENTO = 4,
    TELA_SAIR = 99
} IdTela;

typedef struct Pilha Pilha;

Pilha* pilha_criar();
void pilha_insercao(Pilha *p, IdTela id);
IdTela pilha_remocao(Pilha *p);
IdTela pilha_topo(Pilha *p);
int pilha_vazia(Pilha *p);
void pilha_destruir(Pilha *p);

#endif