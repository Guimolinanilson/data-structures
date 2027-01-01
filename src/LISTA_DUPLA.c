#include "LISTA_DUPLA.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct NoDuplo {
    Chamado dados;
    struct NoDuplo *anterior;
    struct NoDuplo *proximo;
} NoDuplo;

struct ListaDupla {
    NoDuplo *inicio;
    NoDuplo *fim;
    int quantidade;
};

ListaDupla* ld_criar() {
    ListaDupla *l = (ListaDupla*) malloc(sizeof(ListaDupla));
    if (l) {
        l->inicio = NULL;
        l->fim = NULL;
        l->quantidade = 0;
    }
    return l;
}

void ld_inserir(ListaDupla *l, Chamado dados) {
    NoDuplo *novo = (NoDuplo*) malloc(sizeof(NoDuplo));
    if (novo == NULL) return;

    novo->dados = dados;

    if (dados.num_itens > 0) {
        novo->dados.itens_cod = (int*) malloc(dados.num_itens * sizeof(int));
        novo->dados.itens_quant = (int*) malloc(dados.num_itens * sizeof(int));

        if (novo->dados.itens_cod == NULL || novo->dados.itens_quant == NULL) {
            if (novo->dados.itens_cod) free(novo->dados.itens_cod);
            if (novo->dados.itens_quant) free(novo->dados.itens_quant);
            free(novo);
            return;
        }

        for (int i = 0; i < dados.num_itens; i++) {
            novo->dados.itens_cod[i] = dados.itens_cod[i];
            novo->dados.itens_quant[i] = dados.itens_quant[i];
        }
    } else {
        novo->dados.itens_cod = NULL;
        novo->dados.itens_quant = NULL;
    }

    novo->proximo = NULL;
    novo->anterior = l->fim;

    if (l->inicio == NULL) {
        l->inicio = novo;
    } else {
        l->fim->proximo = novo;
    }

    l->fim = novo;
    l->quantidade++;
}

Chamado ld_remover_por_id(ListaDupla *l, int id) {
    NoDuplo *atual = l->inicio;

    while (atual != NULL && atual->dados.id != id) {
        atual = atual->proximo;
    }

    if (atual == NULL) {
        Chamado erro;
        erro.id = -1;
        return erro;
    }

    if (atual->anterior != NULL) {
        atual->anterior->proximo = atual->proximo;
    } else {
        l->inicio = atual->proximo;
    }

    if (atual->proximo != NULL) {
        atual->proximo->anterior = atual->anterior;
    } else {
        l->fim = atual->anterior;
    }

    Chamado retorno = atual->dados;

    free(atual);
    l->quantidade--;

    return retorno;
}

void ld_destruir(ListaDupla *l) {
    NoDuplo *atual = l->inicio;
    while (atual != NULL) {
        NoDuplo *temp = atual;
        atual = atual->proximo;

        if (temp->dados.itens_cod) free(temp->dados.itens_cod);
        if (temp->dados.itens_quant) free(temp->dados.itens_quant);
        free(temp);
    }
    free(l);
}

int ld_vazia(ListaDupla *l) {
    return (l->inicio == NULL);
}
Chamado ld_remover_primeiro(ListaDupla *l) {

    if (l == NULL || l->inicio == NULL) {
        Chamado erro;
        erro.id = -1; 
        return erro;
    }

    
    NoDuplo *removido = l->inicio;
    Chamado dados = removido->dados;
    l->inicio = removido->proximo;
    
    
    if (l->inicio == NULL) {
        l->fim = NULL;
    } else {
        l->inicio->anterior = NULL;
    }
    free(removido);
    l->quantidade--;

    return dados;
}