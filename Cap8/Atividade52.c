#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_DESCRICAO 50

typedef struct {
    int id;
    char descricao[TAM_DESCRICAO];
} Acao;

typedef struct No {
    Acao acao;
    struct No *prox;
} No;

typedef struct {
    No *topo;
} Pilha;

void inicializar(Pilha *pilha) {
    pilha->topo = NULL;
}

int push(Pilha *pilha, Acao acao) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        return 0;
    }
    novo->acao = acao;
    novo->prox = pilha->topo;
    pilha->topo = novo;
    return 1;
}

void exibir(const Pilha *pilha) {
    if (pilha->topo == NULL) {
        printf("Pilha vazia.\n");
        return;
    }
    printf("TOPO\n");
    for (const No *atual = pilha->topo; atual != NULL; atual = atual->prox) {
        printf("  [%d] %s\n", atual->acao.id, atual->acao.descricao);
    }
    printf("BASE\n");
}

int pop(Pilha *pilha, Acao *removida) {
    if (pilha->topo == NULL) {
        return 0;
    }
    No *remover = pilha->topo;
    if (removida != NULL) {
        *removida = remover->acao;
    }
    pilha->topo = remover->prox;
    free(remover);
    return 1;
}

void liberar(Pilha *pilha) {
    while (pop(pilha, NULL)) {
    }
}

Acao criarAcao(int id, const char *descricao) {
    Acao acao;
    acao.id = id;
    strncpy(acao.descricao, descricao, TAM_DESCRICAO - 1);
    acao.descricao[TAM_DESCRICAO - 1] = '\0';
    return acao;
}

void testarPilhaVazia(void) {
    Pilha pilha;
    Acao removida;

    printf("=== Teste: pilha vazia ===\n");
    inicializar(&pilha);
    exibir(&pilha);
    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    } else {
        printf("Pop falhou: nao havia elemento para remover.\n");
    }
    liberar(&pilha);
    printf("\n");
}

void testarUmElemento(void) {
    Pilha pilha;
    Acao removida;

    printf("=== Teste: um elemento ===\n");
    inicializar(&pilha);
    push(&pilha, criarAcao(1, "Abrir chamado"));
    exibir(&pilha);
    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    }
    exibir(&pilha);
    if (!pop(&pilha, &removida)) {
        printf("Pop falhou: nao havia elemento para remover.\n");
    }
    liberar(&pilha);
    printf("\n");
}

void testarVariosElementos(void) {
    Pilha pilha;
    Acao removida;

    printf("=== Teste: varios elementos ===\n");
    inicializar(&pilha);
    push(&pilha, criarAcao(1, "Abrir chamado"));
    push(&pilha, criarAcao(2, "Consultar cliente"));
    push(&pilha, criarAcao(3, "Registrar reclamacao"));
    push(&pilha, criarAcao(4, "Encaminhar ao suporte"));
    exibir(&pilha);

    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    }
    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    }
    exibir(&pilha);

    liberar(&pilha);
    exibir(&pilha);
    printf("\n");
}

int main(void) {
    testarPilhaVazia();
    testarUmElemento();
    testarVariosElementos();
    return 0;
}
