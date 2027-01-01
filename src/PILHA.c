#include "PILHA.h"
#include <stdlib.h>

typedef struct NoPilha {
    IdTela id;
    struct NoPilha *prox;
} NoPilha;

struct Pilha {
    NoPilha *topo;
    int quantidade;
};

Pilha* pilha_criar() {
    Pilha *p = (Pilha*) malloc(sizeof(Pilha));
    if (p != NULL) {
        p->topo = NULL;
        p->quantidade = 0;
    }
    return p;
}

void pilha_insercao(Pilha *p, IdTela id) {
    NoPilha *novo = (NoPilha*) malloc(sizeof(NoPilha));
    if (novo == NULL) return;
    
    novo->id = id;
    novo->prox = p->topo;
    p->topo = novo;
    p->quantidade++;
}

IdTela pilha_remocao(Pilha *p) {
    if (p->topo == NULL) {
        return TELA_PRINCIPAL;
    }
    
    NoPilha *removido = p->topo;
    IdTela id_retorno = removido->id;
    
    p->topo = removido->prox;
    
    free(removido);
    p->quantidade--;
    
    return id_retorno;
}

IdTela pilha_topo(Pilha *p) {
    if (p->topo == NULL) {
        return TELA_PRINCIPAL;
    }
    return p->topo->id;
}

int pilha_vazia(Pilha *p) {
    return (p->topo == NULL);
}

void pilha_destruir(Pilha *p) {
    while (p->topo != NULL) {
        NoPilha *removido = p->topo;
        p->topo = p->topo->prox;
        free(removido);
    }
    free(p);
}