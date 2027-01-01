#ifndef FILA_PRIORIDADE_MAXIMA_H
#define FILA_PRIORIDADE_MAXIMA_H
#include "tipos.h"
typedef struct {
    Chamado *dados; 
    int capacidade;
    int tamanho;
} FilaPrioridadeMaxima;


FilaPrioridadeMaxima* criar_fila_prioridade_maxima(int capacidade);


void heap_inserir(FilaPrioridadeMaxima *fila, Chamado dados);


Chamado heap_extrair_maximo(FilaPrioridadeMaxima *fila);


void heap_liberar(FilaPrioridadeMaxima *fila);

#endif