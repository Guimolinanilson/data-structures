#include "bst_tec.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NoTec {
    int registro;
    char nome[50];
    ListaDupla *chamados_ativos;
    struct NoTec *esq;
    struct NoTec *dir;
} NoTec;

struct BstTec {
    NoTec *raiz;
};

BstTec* bst_criar() {
    BstTec *tec = (BstTec*) malloc(sizeof(BstTec));
    if (tec != NULL) {
        tec->raiz = NULL;
    }
    return tec;
}

static NoTec* criar_no(int registro, char *nome) {
    NoTec *novo = (NoTec*) malloc(sizeof(NoTec));
    if (novo != NULL) {
        novo->registro = registro;
        strcpy(novo->nome, nome);
        novo->esq = NULL;
        novo->dir = NULL;
        novo->chamados_ativos = ld_criar(); 
    }
    return novo;
}

static NoTec* inserir_recursivo(NoTec *raiz, int registro, char *nome) {
    if (raiz == NULL) {
        return criar_no(registro, nome);
    }
    if (registro < raiz->registro) {
        raiz->esq = inserir_recursivo(raiz->esq, registro, nome);
    } else if (registro > raiz->registro) {
        raiz->dir = inserir_recursivo(raiz->dir, registro, nome);
    }
    return raiz;
}

void bst_inserir(BstTec *arvore, int registro, char *nome) {
    if (arvore != NULL) {
        arvore->raiz = inserir_recursivo(arvore->raiz, registro, nome);
    }
}

static ListaDupla* buscar_recursivo(NoTec *raiz, int registro) {
    if (raiz == NULL) {
        return NULL;
    }
    if (registro == raiz->registro) {
        return raiz->chamados_ativos;
    }
    if (registro < raiz->registro) {
        return buscar_recursivo(raiz->esq, registro);
    } else {
        return buscar_recursivo(raiz->dir, registro);
    }
}

ListaDupla* bst_buscar_lista(BstTec *arvore, int registro) {
    if (arvore == NULL) return NULL;
    return buscar_recursivo(arvore->raiz, registro);
}

static void liberar_recursivo(NoTec *raiz) {
    if (raiz != NULL) {
        liberar_recursivo(raiz->esq);
        liberar_recursivo(raiz->dir);
        ld_destruir(raiz->chamados_ativos);
        free(raiz);
    }
}

void bst_liberar(BstTec *arvore) {
    if (arvore != NULL) {
        liberar_recursivo(arvore->raiz);
        free(arvore);
    }
}