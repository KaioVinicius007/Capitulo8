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

int estaVazia(const Pilha *pilha) {
    return pilha->topo == NULL;
}

int tamanho(const Pilha *pilha) {
    int total = 0;
    for (const No *atual = pilha->topo; atual != NULL; atual = atual->prox) {
        total++;
    }
    return total;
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

int peek(const Pilha *pilha, Acao *copia) {
    if (estaVazia(pilha) || copia == NULL) {
        return 0;
    }
    *copia = pilha->topo->acao;
    return 1;
}

void exibir(const Pilha *pilha) {
    if (estaVazia(pilha)) {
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
    if (estaVazia(pilha)) {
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

int informarDesfazer(const Pilha *pilha) {
    Acao proxima;
    if (!peek(pilha, &proxima)) {
        printf("Nada para desfazer.\n");
        return 0;
    }
    printf("Proxima acao a desfazer: [%d] %s\n", proxima.id, proxima.descricao);
    return 1;
}

int desfazerUltima(Pilha *pilha) {
    Acao removida;
    if (!pop(pilha, &removida)) {
        printf("Nada para desfazer.\n");
        return 0;
    }
    printf("Desfeita: [%d] %s\n", removida.id, removida.descricao);
    return 1;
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
    Acao copia;
    Acao removida;

    printf("=== Teste: pilha vazia ===\n");
    inicializar(&pilha);
    printf("Esta vazia: %s\n", estaVazia(&pilha) ? "sim" : "nao");
    printf("Tamanho: %d\n", tamanho(&pilha));
    exibir(&pilha);
    if (peek(&pilha, &copia)) {
        printf("Topo: [%d] %s\n", copia.id, copia.descricao);
    } else {
        printf("Peek falhou: pilha vazia.\n");
    }
    informarDesfazer(&pilha);
    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    } else {
        printf("Pop falhou: nao havia elemento para remover.\n");
    }
    desfazerUltima(&pilha);
    liberar(&pilha);
    printf("\n");
}

void testarUmElemento(void) {
    Pilha pilha;
    Acao copia;
    Acao removida;
    int antes;
    int depois;

    printf("=== Teste: um elemento ===\n");
    inicializar(&pilha);
    push(&pilha, criarAcao(1, "Abrir chamado"));
    printf("Esta vazia: %s\n", estaVazia(&pilha) ? "sim" : "nao");

    antes = tamanho(&pilha);
    if (peek(&pilha, &copia)) {
        printf("Topo: [%d] %s\n", copia.id, copia.descricao);
    }
    depois = tamanho(&pilha);
    printf("Tamanho antes do peek: %d | depois: %d\n", antes, depois);
    exibir(&pilha);

    informarDesfazer(&pilha);
    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    }
    printf("Esta vazia: %s\n", estaVazia(&pilha) ? "sim" : "nao");
    exibir(&pilha);
    if (!peek(&pilha, &copia)) {
        printf("Peek falhou: pilha vazia.\n");
    }
    if (!pop(&pilha, &removida)) {
        printf("Pop falhou: nao havia elemento para remover.\n");
    }
    liberar(&pilha);
    printf("\n");
}

void testarVariosElementos(void) {
    Pilha pilha;
    Acao copia;
    Acao removida;
    int antes;
    int depois;

    printf("=== Teste: varios elementos ===\n");
    inicializar(&pilha);
    push(&pilha, criarAcao(1, "Abrir chamado"));
    push(&pilha, criarAcao(2, "Consultar cliente"));
    push(&pilha, criarAcao(3, "Registrar reclamacao"));
    push(&pilha, criarAcao(4, "Encaminhar ao suporte"));
    exibir(&pilha);

    antes = tamanho(&pilha);
    if (peek(&pilha, &copia)) {
        printf("Topo: [%d] %s\n", copia.id, copia.descricao);
    }
    depois = tamanho(&pilha);
    printf("Tamanho antes do peek: %d | depois: %d\n", antes, depois);
    exibir(&pilha);

    informarDesfazer(&pilha);
    desfazerUltima(&pilha);
    informarDesfazer(&pilha);
    if (pop(&pilha, &removida)) {
        printf("Removida: [%d] %s\n", removida.id, removida.descricao);
    }
    exibir(&pilha);

    liberar(&pilha);
    printf("Esta vazia: %s\n", estaVazia(&pilha) ? "sim" : "nao");
    exibir(&pilha);
    printf("\n");
}

int main(void) {
    testarPilhaVazia();
    testarUmElemento();
    testarVariosElementos();
    return 0;
}
