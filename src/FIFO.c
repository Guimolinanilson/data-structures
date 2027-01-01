#include "FIFO.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct No {
    Chamado dados;
    struct No *proximo;
} No;

struct Fifo {
    No *inicio;
    No *fim;
    int quantidade;
};

Fifo* fifo_criar() {
    Fifo *f = (Fifo*) malloc(sizeof(Fifo));
    if (f != NULL) {
        f->inicio = NULL;
        f->fim = NULL;
        f->quantidade = 0;
    }
    return f;
}

void fifo_inserir(Fifo *f, Chamado dados) {
    No *novo = (No*) malloc(sizeof(No));
    if (novo == NULL) return;

    novo->dados = dados; 
    if (dados.num_itens > 0) {
        novo->dados.itens_cod = (int*) malloc(dados.num_itens * sizeof(int));
        novo->dados.itens_quant = (int*) malloc(dados.num_itens * sizeof(int));

        if (novo->dados.itens_cod == NULL || novo->dados.itens_quant == NULL) {
            if(novo->dados.itens_cod) free(novo->dados.itens_cod);
            if(novo->dados.itens_quant) free(novo->dados.itens_quant);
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
    
    if (f->inicio == NULL) {
        f->inicio = novo;
    } else {
        f->fim->proximo = novo;
    }
    f->fim = novo;
    f->quantidade++;
}


Chamado fifo_remover(Fifo *f) {
   
    if (f->inicio == NULL) {
        Chamado erro;
        erro.id = -1; 
        return erro;
    }

    
    No *removido = f->inicio;
    
  
    Chamado dados_retorno = removido->dados;
    f->inicio = f->inicio->proximo;
    if (f->inicio == NULL) {
        f->fim = NULL;
    }
    free(removido);
    f->quantidade--;

    return dados_retorno;
}

int fifo_vazia(Fifo *f) {
    return (f->inicio == NULL);
}

void fifo_destruir(Fifo *f) {
    if (f == NULL) return;
    
    No *atual = f->inicio;
    while (atual != NULL) {
        No *temp = atual;
        atual = atual->proximo;
        
        if (temp->dados.itens_cod != NULL) free(temp->dados.itens_cod);
        if (temp->dados.itens_quant != NULL) free(temp->dados.itens_quant);
        free(temp);
    }
    free(f);
}