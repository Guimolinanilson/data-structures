#ifndef BST_ESTOQUE_H
#define BST_ESTOQUE_H

typedef struct BstEstoque BstEstoque;

BstEstoque* bst_estoque_criar();

void bst_estoque_inserir(BstEstoque *arvore, int codigo, int quantidade, char *descricao);
int bst_estoque_verificar_qtd(BstEstoque *arvore, int codigo);
int bst_estoque_alterar_qtd(BstEstoque *arvore, int codigo, int delta);

void bst_estoque_liberar(BstEstoque *arvore);

#endif