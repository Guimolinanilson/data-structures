#ifndef TIPOS_H
#define TIPOS_H

typedef struct {
    int id;
    int prioridade;        
    char solicitante[100];
    char descricao[500];
    int *itens_cod;      
    int *itens_quant;    
    int num_itens;       
} Chamado;

#endif