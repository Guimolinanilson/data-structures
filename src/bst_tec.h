#ifndef BST_TEC_H
#define BST_TEC_H

#include "tipos.h"
#include "LISTA_DUPLA.h" 

typedef struct BstTec BstTec;

BstTec* bst_criar();
void bst_inserir(BstTec *arvore, int registro, char *nome);
ListaDupla* bst_buscar_lista(BstTec *arvore, int registro);
void bst_liberar(BstTec *arvore);

#endif