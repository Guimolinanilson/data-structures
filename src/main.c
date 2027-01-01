#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tipos.h"
#include "FIFO.h"
#include "fila_prioridade_maxima.h"
#include "LISTA_DUPLA.h"
#include "PILHA.h"
#include "bst_tec.h"
#include "bst_estoque.h"

void limpar_tela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pausar() {
    printf("\n[SISTEMA] Pressione ENTER para continuar...");
    getchar(); getchar(); 
}

const char* obter_nome_tecnico_aux(int id) {
    switch(id) {
        case 10: return "Alice (Suporte N1)";
        case 20: return "Bob (Redes)";
        case 30: return "Charlie (Hardware)";
        default: return "Tecnico Desconhecido";
    }
}

void exibir_historico_global(ListaDupla *historico) {
    if (ld_vazia(historico)) {
        printf("[INFO] Historico vazio.\n");
        return;
    }

    printf("\n=== HISTORICO DE CHAMADOS ENCERRADOS ===\n");
    ListaDupla *temp = ld_criar();
    
    while (!ld_vazia(historico)) {
        Chamado c = ld_remover_primeiro(historico);
        printf("| ID: %d | Solic: %s | Desc: %s\n", c.id, c.solicitante, c.descricao);
        ld_inserir(temp, c);
        if(c.itens_cod) free(c.itens_cod);
        if(c.itens_quant) free(c.itens_quant);
    }
    while (!ld_vazia(temp)) {
        Chamado c = ld_remover_primeiro(temp);
        ld_inserir(historico, c);
        if(c.itens_cod) free(c.itens_cod);
        if(c.itens_quant) free(c.itens_quant);
    }
    ld_destruir(temp);
    printf("========================================\n");
}

void verificar_suspensos_pos_estoque(ListaDupla *suspensos, BstEstoque *est, FilaPrioridadeMaxima *h) {
    if (ld_vazia(suspensos)) return;

    printf("\n[SISTEMA] Estoque alterado. Auditando chamados suspensos...\n");
    
    ListaDupla *ainda_pendentes = ld_criar(); 
    int recuperados = 0;

    while (!ld_vazia(suspensos)) {
        Chamado c = ld_remover_primeiro(suspensos); 
        
        int temTudo = 1;
        for (int i = 0; i < c.num_itens; i++) {
            int qtdEstoque = bst_estoque_verificar_qtd(est, c.itens_cod[i]);
            if (qtdEstoque < c.itens_quant[i]) {
                temTudo = 0; 
                break;
            }
        }

        if (temTudo) {
            printf(" -> [RESGATE] Chamado ID %d agora possui material! Movendo para o Heap.\n", c.id);
            c.prioridade = 101; 
            heap_inserir(h, c);
            recuperados++;
        } else {
            ld_inserir(ainda_pendentes, c);
        }

        if(c.itens_cod) free(c.itens_cod);
        if(c.itens_quant) free(c.itens_quant);
    }

    while (!ld_vazia(ainda_pendentes)) {
        Chamado c = ld_remover_primeiro(ainda_pendentes);
        ld_inserir(suspensos, c);
        if(c.itens_cod) free(c.itens_cod); 
        if(c.itens_quant) free(c.itens_quant);
    }
    
    ld_destruir(ainda_pendentes); 

    if (recuperados == 0) printf("[SISTEMA] Nenhum chamado suspenso pôde ser recuperado.\n");
}


void tela_principal(Pilha *p);
void tela_abertura(Pilha *p, Fifo *f, FilaPrioridadeMaxima *h);
void tela_atendimento(Pilha *p, Fifo *f, FilaPrioridadeMaxima *h, ListaDupla *suspensos, ListaDupla *historico, BstTec *tec, BstEstoque *est);
void tela_estoque(Pilha *p, BstEstoque *est, ListaDupla *suspensos, FilaPrioridadeMaxima *h);
void inicializar_dados(BstTec *t, BstEstoque *e, Fifo *f, FilaPrioridadeMaxima *h);

int main() {
    Fifo *filaNormal = fifo_criar();
    FilaPrioridadeMaxima *heapUrgente = criar_fila_prioridade_maxima(50);
    ListaDupla *listaSuspensos = ld_criar(); 
    ListaDupla *listaHistorico = ld_criar(); 
    Pilha *navegacao = pilha_criar();
    BstTec *arvoreTecnicos = bst_criar();
    BstEstoque *arvoreEstoque = bst_estoque_criar();

    inicializar_dados(arvoreTecnicos, arvoreEstoque, filaNormal, heapUrgente);

    pilha_insercao(navegacao, TELA_PRINCIPAL);

    while (!pilha_vazia(navegacao)) {
        limpar_tela();
        IdTela atual = pilha_topo(navegacao);
        if (atual == TELA_SAIR) break;

        switch (atual) {
            case TELA_PRINCIPAL:
                tela_principal(navegacao);
                break;
            case TELA_ABERTURA:
                tela_abertura(navegacao, filaNormal, heapUrgente);
                break;
            case TELA_ATENDIMENTO:
                tela_atendimento(navegacao, filaNormal, heapUrgente, listaSuspensos, listaHistorico, arvoreTecnicos, arvoreEstoque);
                break;
            case TELA_ESTOQUE:
                tela_estoque(navegacao, arvoreEstoque, listaSuspensos, heapUrgente);
                break;
            default:
                pilha_remocao(navegacao);
        }
    }

    printf("\n[SHUTDOWN] Sistema encerrado. Memoria liberada.\n");
    return 0;
}

void adicionar_chamado_teste(int id, int prioridade, char* desc, int item_cod, int item_qtd, Fifo *f, FilaPrioridadeMaxima *h) {
    Chamado c;
    c.id = id;
    c.prioridade = prioridade;
    strcpy(c.descricao, desc);
    strcpy(c.solicitante, "Tester");
    c.num_itens = 1;
    c.itens_cod = malloc(sizeof(int));
    c.itens_quant = malloc(sizeof(int));
    c.itens_cod[0] = item_cod;
    c.itens_quant[0] = item_qtd;
    if (prioridade >= 50) heap_inserir(h, c);
    else fifo_inserir(f, c);
    free(c.itens_cod);
    free(c.itens_quant);
}

void inicializar_dados(BstTec *t, BstEstoque *e, Fifo *f, FilaPrioridadeMaxima *h) {
    bst_inserir(t, 10, "Alice (Suporte N1)");
    bst_inserir(t, 20, "Bob (Redes)");
    bst_inserir(t, 30, "Charlie (Hardware)");
    bst_estoque_inserir(e, 100, 10, "Mouse USB");
    bst_estoque_inserir(e, 101, 5, "Teclado Mecanico");
    bst_estoque_inserir(e, 102, 0, "Cabo HDMI (EM FALTA)"); 
   // adicionar_chamado_teste(20, 80, "Teclado Quebrado (Urgente)", 101, 1, f, h);
    //adicionar_chamado_teste(10, 10, "Mouse falhando (Normal)", 100, 1, f, h);
    //adicionar_chamado_teste(30, 90, "Projetor sem cabo (Sem Estoque)", 102, 1, f, h);
}

void tela_principal(Pilha *p) {
    printf("========================================\n");
    printf("      SISTEMA HELP DESK INTEGRADO       \n");
    printf("========================================\n");
    printf("1. Abrir Novo Chamado\n");
    printf("2. Painel do Tecnico (Atender e Finalizar)\n");
    printf("3. Gestao de Estoque\n");
    printf("0. Sair\n");
    printf("========================================\n");
    printf("Escolha: ");
    int op;
    scanf("%d", &op);

    switch(op) {
        case 1: pilha_insercao(p, TELA_ABERTURA); break;
        case 2: pilha_insercao(p, TELA_ATENDIMENTO); break;
        case 3: pilha_insercao(p, TELA_ESTOQUE); break;
        case 4: pilha_insercao(p, TELA_CANCELAMENTO); break;
        case 0: pilha_insercao(p, TELA_SAIR); break;
    }
}

void tela_abertura(Pilha *p, Fifo *f, FilaPrioridadeMaxima *h) {
    Chamado c;
    printf("=== ABERTURA DE CHAMADO ===\n");
    
    printf("ID do Chamado: ");
    scanf("%d", &c.id);
    getchar(); 

    printf("Nome do Solicitante: ");
    scanf("%[^\n]", c.solicitante);
    getchar();

    printf("Descricao do Problema: ");
    scanf("%[^\n]", c.descricao);
    
    printf("Prioridade (0-100): ");
    scanf("%d", &c.prioridade);
    c.num_itens = 1;
    c.itens_cod = malloc(sizeof(int));
    c.itens_quant = malloc(sizeof(int));
    printf("Cod. Item Necessario (Ex: 100-Mouse, 102-Cabo): ");
    scanf("%d", &c.itens_cod[0]);
    c.itens_quant[0] = 1; 

    if (c.prioridade >= 50) {
        printf("[SISTEMA] Prioridade ALTA detectada. Enviando para HEAP.\n");
        heap_inserir(h, c);
    } else {
        printf("[SISTEMA] Prioridade Normal. Enviando para FIFO.\n");
        fifo_inserir(f, c);
    }
    free(c.itens_cod);
    free(c.itens_quant);
    pausar();
    pilha_remocao(p); 
}

void tela_atendimento(Pilha *p, Fifo *f, FilaPrioridadeMaxima *h, ListaDupla *suspensos, ListaDupla *historico, BstTec *tec, BstEstoque *est) {
    int idTec;
    printf("=== PAINEL DE ATENDIMENTO ===\n");
    printf("Digite seu ID de Tecnico (10, 20, 30): ");
    scanf("%d", &idTec);

    ListaDupla *minhaLista = bst_buscar_lista(tec, idTec);
    if (minhaLista == NULL) {
        printf("[ERRO] Tecnico nao encontrado!\n");
        pausar();
        return; 
    }
    const char* nomeTec = obter_nome_tecnico_aux(idTec);
    printf("\nBem-vindo, %s [ID: %d].\n", nomeTec, idTec);
    printf("1. Pegar NOVO chamado (Fila/Heap)\n");
    printf("2. FINALIZAR um chamado (Mover para Historico)\n");
    printf("3. Ver Historico Geral (Chamados Encerrados)\n"); 
    printf("0. Voltar\n");
    int op;
    scanf("%d", &op);

    if (op == 0) {
        pilha_remocao(p);
        return;
    }

    if (op == 1) {
        Chamado atual = heap_extrair_maximo(h);
        if (atual.id == -1) { 
            printf("[INFO] Fila Urgente vazia. Verificando Normal...\n");
            atual = fifo_remover(f);
        }

        if (atual.id == -1) {
            printf("[INFO] Nao ha chamados pendentes em nenhuma fila!\n");
            pausar();
            return;
        }
        printf("\n>>> Detalhes do Chamado <<<\n");
        printf("ID: %d\nPrioridade: %d\nSolicitante: %s\nDescricao: %s\n", 
               atual.id, atual.prioridade, atual.solicitante, atual.descricao);
        printf("Item Necessario: Cod %d (Qtd: %d)\n", atual.itens_cod[0], atual.itens_quant[0]);

        int temPeca = 1; 
        for (int i = 0; i < atual.num_itens; i++) {
            int qtdEstoque = bst_estoque_verificar_qtd(est, atual.itens_cod[i]);
            if (qtdEstoque < atual.itens_quant[i]) {
                temPeca = 0;
                printf("[ESTOQUE] FALTA MATERIAL! Item %d tem %d, precisa de %d.\n", 
                    atual.itens_cod[i], qtdEstoque, atual.itens_quant[i]);
                break;
            }
        }

        if (temPeca) {
            for (int i = 0; i < atual.num_itens; i++) {
                bst_estoque_alterar_qtd(est, atual.itens_cod[i], -atual.itens_quant[i]);
            }
            ld_inserir(minhaLista, atual);
            printf("[SUCESSO] Material debitado. Chamado %d esta EM ATENDIMENTO com voce.\n", atual.id);
        } else {
            ld_inserir(suspensos, atual);
            printf("[AVISO] Chamado %d movido para lista de SUSPENSOS por falta de peca.\n", atual.id);
        }

        if(atual.itens_cod) free(atual.itens_cod);
        if(atual.itens_quant) free(atual.itens_quant);
    } 
    else if (op == 2) {
        if (ld_vazia(minhaLista)) {
            printf("[ERRO] Voce nao tem chamados em andamento para finalizar.\n");
        } else {
            int idFinalizar;
            printf("Digite o ID do chamado para encerrar: ");
            scanf("%d", &idFinalizar);

            Chamado c = ld_remover_por_id(minhaLista, idFinalizar);

            if (c.id != -1) {
                strcat(c.descricao, " [ENCERRADO]"); 
                ld_inserir(historico, c);
                printf("[SUCESSO] Chamado %d finalizado e arquivado no Historico.\n", c.id);

                if(c.itens_cod) free(c.itens_cod);
                if(c.itens_quant) free(c.itens_quant);
            } else {
                printf("[ERRO] Chamado ID %d nao encontrado na sua lista.\n", idFinalizar);
            }
        }
    }
    else if (op == 3) {
        exibir_historico_global(historico);
    }

    pausar();
}

void tela_estoque(Pilha *p, BstEstoque *est, ListaDupla *suspensos, FilaPrioridadeMaxima *h) {
    printf("=== GESTAO DE ESTOQUE ===\n");
    printf("1. Adicionar/Repor Item\n");
    printf("2. Consultar Item\n");
    printf("0. Voltar\n");
    int op;
    scanf("%d", &op);

    if (op == 0) {
        pilha_remocao(p);
        return;
    }

    int cod, qtd;
    char desc[100];

    if (op == 1) {
        printf("Codigo do Item: "); scanf("%d", &cod);
        printf("Quantidade a adicionar: "); scanf("%d", &qtd);
        
        if (bst_estoque_verificar_qtd(est, cod) == -1) {
             printf("Descricao (novo item): "); 
             getchar(); scanf("%[^\n]", desc);
        } else {
             strcpy(desc, "Ignorado"); 
        }
        
        bst_estoque_inserir(est, cod, qtd, desc);
        printf("[SUCESSO] Estoque atualizado.\n");

        verificar_suspensos_pos_estoque(suspensos, est, h); 
    } 
    else if (op == 2) {
        printf("Codigo do Item: "); scanf("%d", &cod);
        int q = bst_estoque_verificar_qtd(est, cod);
        if (q == -1) printf("[ERRO] Item nao cadastrado.\n");
        else printf("[CONSULTA] Item %d tem %d unidades disponiveis.\n", cod, q);
    }
    
    pausar();
}