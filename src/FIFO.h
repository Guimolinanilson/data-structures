#ifndef FIFO_H
#define FIFO_H
#include "tipos.h"

typedef struct Fifo Fifo;

Fifo* fifo_criar();
void fifo_destruir(Fifo *f);
void fifo_inserir(Fifo *f, Chamado dados);
Chamado fifo_remover(Fifo *f);
int fifo_vazia(Fifo *f);

#endif