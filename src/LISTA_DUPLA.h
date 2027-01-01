#ifndef LISTA_DUPLA_H
#define LISTA_DUPLA_H
#include "tipos.h"


typedef struct ListaDupla ListaDupla;

ListaDupla* ld_criar();
void ld_inserir(ListaDupla *l, Chamado dados);
Chamado ld_remover_por_id(ListaDupla *l, int id);
Chamado ld_remover_primeiro(ListaDupla *l);
void ld_destruir(ListaDupla *l);
int ld_vazia(ListaDupla *l);

#endif