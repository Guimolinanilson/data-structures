#include "bst_estoque.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NoEstoque {
    int codigo;
    int quantidade;
    char descricao[100];
    struct NoEstoque *esq;
    struct NoEstoque *dir;
} NoEstoque;

struct BstEstoque {
    NoEstoque *raiz;
};

BstEstoque* bst_estoque_criar() {
    BstEstoque *e = (BstEstoque*) malloc(sizeof(BstEstoque));
    if (e != NULL) {
        e->raiz = NULL;
    }
    return e;
}

static NoEstoque* criar_no_estoque(int codigo, int quantidade, char *descricao) {
    NoEstoque *novo = (NoEstoque*) malloc(sizeof(NoEstoque));
    if (novo != NULL) {
        novo->codigo = codigo;
        novo->quantidade = quantidade;
        strncpy(novo->descricao, descricao, 99);
        novo->descricao[99] = '\0'; 
        novo->esq = NULL;
        novo->dir = NULL;
    }
    return novo;
}

static NoEstoque* inserir_recursivo(NoEstoque *raiz, int codigo, int quantidade, char *descricao) {
    if (raiz == NULL) {
        return criar_no_estoque(codigo, quantidade, descricao);
    }
    if (codigo < raiz->codigo) {
        raiz->esq = inserir_recursivo(raiz->esq, codigo, quantidade, descricao);
    } else if (codigo > raiz->codigo) {
        raiz->dir = inserir_recursivo(raiz->dir, codigo, quantidade, descricao);
    } else {
        raiz->quantidade += quantidade;
    }
    return raiz;
}

void bst_estoque_inserir(BstEstoque *arvore, int codigo, int quantidade, char *descricao) {
    if (arvore != NULL) {
        arvore->raiz = inserir_recursivo(arvore->raiz, codigo, quantidade, descricao);
    }
}

static int buscar_qtd_recursivo(NoEstoque *raiz, int codigo) {
    if (raiz == NULL) {
        return -1; 
    }
    if (codigo == raiz->codigo) {
        return raiz->quantidade;
    }
    if (codigo < raiz->codigo) {
        return buscar_qtd_recursivo(raiz->esq, codigo);
    } else {
        return buscar_qtd_recursivo(raiz->dir, codigo);
    }
}

int bst_estoque_verificar_qtd(BstEstoque *arvore, int codigo) {
    if (arvore == NULL) return -1;
    return buscar_qtd_recursivo(arvore->raiz, codigo);
}

static int alterar_qtd_recursivo(NoEstoque *raiz, int codigo, int delta) {
    if (raiz == NULL) {
        return 0; 
    }
    if (codigo == raiz->codigo) {
        raiz->quantidade += delta;
        return 1;
    }
    if (codigo < raiz->codigo) {
        return alterar_qtd_recursivo(raiz->esq, codigo, delta);
    } else {
        return alterar_qtd_recursivo(raiz->dir, codigo, delta);
    }
}

int bst_estoque_alterar_qtd(BstEstoque *arvore, int codigo, int delta) {
    if (arvore == NULL) return 0;
    return alterar_qtd_recursivo(arvore->raiz, codigo, delta);
}

static void liberar_recursivo(NoEstoque *raiz) {
    if (raiz != NULL) {
        liberar_recursivo(raiz->esq);
        liberar_recursivo(raiz->dir);
        free(raiz);
    }
}

void bst_estoque_liberar(BstEstoque *arvore) {
    if (arvore != NULL) {
        liberar_recursivo(arvore->raiz);
        free(arvore);
    }
}