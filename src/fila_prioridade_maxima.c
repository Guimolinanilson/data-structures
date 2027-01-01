#include "fila_prioridade_maxima.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h> 

static void trocar(Chamado *a, Chamado *b) {
    Chamado temp = *a;
    *a = *b;
    *b = temp;
}
static void arrumar_acima(FilaPrioridadeMaxima *fila, int indice) {
    if (indice == 0) return;
    int pai = (indice - 1) / 2;
    if (fila->dados[indice].prioridade > fila->dados[pai].prioridade) {
        trocar(&fila->dados[indice], &fila->dados[pai]);
        arrumar_acima(fila, pai); 
    }
}

static void arrumar_abaixo(FilaPrioridadeMaxima *fila, int indice) {
    int esquerda = 2 * indice + 1;
    int direita = 2 * indice + 2;
    int maior = indice;

    if (esquerda < fila->tamanho && 
        fila->dados[esquerda].prioridade > fila->dados[maior].prioridade) {
        maior = esquerda;
    }

    
    if (direita < fila->tamanho && 
        fila->dados[direita].prioridade > fila->dados[maior].prioridade) {
        maior = direita;
    }

    
    if (maior != indice) {
        trocar(&fila->dados[indice], &fila->dados[maior]);
        arrumar_abaixo(fila, maior);
    }
}

FilaPrioridadeMaxima* criar_fila_prioridade_maxima(int capacidade) {
    FilaPrioridadeMaxima *fila = (FilaPrioridadeMaxima*)malloc(sizeof(FilaPrioridadeMaxima));
   
    fila->dados = (Chamado*)malloc(capacidade * sizeof(Chamado));
    fila->capacidade = capacidade;
    fila->tamanho = 0;
    return fila;
}

void heap_inserir(FilaPrioridadeMaxima *fila, Chamado dados) {
    if (fila->tamanho == fila->capacidade) {
        printf("Erro: Overflow do Heap (Fila Cheia)\n");
        return;
    }

    int indice = fila->tamanho;
    fila->tamanho++;
    fila->dados[indice] = dados; 
    if (dados.num_itens > 0) {
        fila->dados[indice].itens_cod = (int*)malloc(dados.num_itens * sizeof(int));
        fila->dados[indice].itens_quant = (int*)malloc(dados.num_itens * sizeof(int));
        if (fila->dados[indice].itens_cod == NULL || fila->dados[indice].itens_quant == NULL) {
             printf("Erro de alocacao no heap\n");
             return;
        }

        for (int i = 0; i < dados.num_itens; i++) {
            fila->dados[indice].itens_cod[i] = dados.itens_cod[i];
            fila->dados[indice].itens_quant[i] = dados.itens_quant[i];
        }
    } else {
        fila->dados[indice].itens_cod = NULL;
        fila->dados[indice].itens_quant = NULL;
    }
    arrumar_acima(fila, indice);
}

Chamado heap_extrair_maximo(FilaPrioridadeMaxima *fila) {
    if (fila->tamanho == 0) {
        Chamado erro;
        erro.id = -1; 
        return erro;
    }
    Chamado maximo = fila->dados[0];
    fila->dados[0] = fila->dados[fila->tamanho - 1];
    fila->tamanho--;
    arrumar_abaixo(fila, 0);
    return maximo;
}

void heap_liberar(FilaPrioridadeMaxima *fila) {
    for (int i = 0; i < fila->tamanho; i++) {
        if (fila->dados[i].itens_cod != NULL) free(fila->dados[i].itens_cod);
        if (fila->dados[i].itens_quant != NULL) free(fila->dados[i].itens_quant);
    }
    free(fila->dados);
    free(fila);
}