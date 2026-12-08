#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define TAM_DESCRICAO 50
#define ARQUIVO_HISTORICO "historico.bin"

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

#define TAM_NOME 30

typedef struct {
    int id;
    char nome[TAM_NOME];
} Jogador;

typedef struct NoFila {
    Jogador jogador;
    struct NoFila *prox;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
} Fila;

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

void inverter(Pilha *pilha) {
    No *anterior = NULL;
    No *atual = pilha->topo;
    while (atual != NULL) {
        No *proximo = atual->prox;
        atual->prox = anterior;
        anterior = atual;
        atual = proximo;
    }
    pilha->topo = anterior;
}

int pilhasIguais(const Pilha *a, const Pilha *b) {
    const No *na = a->topo;
    const No *nb = b->topo;
    while (na != NULL && nb != NULL) {
        if (na->acao.id != nb->acao.id ||
            strcmp(na->acao.descricao, nb->acao.descricao) != 0) {
            return 0;
        }
        na = na->prox;
        nb = nb->prox;
    }
    return na == NULL && nb == NULL;
}

int salvar(const Pilha *pilha, const char *caminho) {
    FILE *arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) {
        return 0;
    }
    for (const No *atual = pilha->topo; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->acao, sizeof(Acao), 1, arquivo) != 1) {
            fclose(arquivo);
            return 0;
        }
    }
    if (fflush(arquivo) != 0) {
        fclose(arquivo);
        return 0;
    }
    if (fclose(arquivo) != 0) {
        return 0;
    }
    return 1;
}

int lerArquivoParaPilha(Pilha *destino, const char *caminho) {
    FILE *arquivo = fopen(caminho, "rb");
    Acao acao;
    int erro;

    if (arquivo == NULL) {
        return errno == ENOENT;
    }
    while (fread(&acao, sizeof(Acao), 1, arquivo) == 1) {
        acao.descricao[TAM_DESCRICAO - 1] = '\0';
        if (!push(destino, acao)) {
            fclose(arquivo);
            return 0;
        }
    }
    erro = ferror(arquivo);
    if (fclose(arquivo) != 0) {
        return 0;
    }
    return !erro;
}

int carregar(Pilha *pilha, const char *caminho) {
    Pilha temporaria;

    inicializar(&temporaria);
    if (!lerArquivoParaPilha(&temporaria, caminho)) {
        liberar(&temporaria);
        return 0;
    }
    inverter(&temporaria);
    liberar(pilha);
    pilha->topo = temporaria.topo;
    return 1;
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

void inicializarFila(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

int filaVazia(const Fila *fila) {
    return fila->inicio == NULL;
}

int tamanhoFila(const Fila *fila) {
    int total = 0;
    for (const NoFila *atual = fila->inicio; atual != NULL; atual = atual->prox) {
        total++;
    }
    return total;
}

int frente(const Fila *fila, Jogador *copia) {
    if (filaVazia(fila) || copia == NULL) {
        return 0;
    }
    *copia = fila->inicio->jogador;
    return 1;
}

int enfileirar(Fila *fila, Jogador jogador) {
    NoFila *novo = (NoFila *)malloc(sizeof(NoFila));
    if (novo == NULL) {
        return 0;
    }
    novo->jogador = jogador;
    novo->prox = NULL;
    if (filaVazia(fila)) {
        fila->inicio = novo;
    } else {
        fila->fim->prox = novo;
    }
    fila->fim = novo;
    return 1;
}

void exibirFila(const Fila *fila) {
    if (filaVazia(fila)) {
        printf("Fila vazia.\n");
        return;
    }
    printf("INICIO\n");
    for (const NoFila *atual = fila->inicio; atual != NULL; atual = atual->prox) {
        printf("  [%d] %s\n", atual->jogador.id, atual->jogador.nome);
    }
    printf("FIM\n");
}

int desenfileirar(Fila *fila, Jogador *removido) {
    if (filaVazia(fila)) {
        return 0;
    }
    NoFila *remover = fila->inicio;
    if (removido != NULL) {
        *removido = remover->jogador;
    }
    fila->inicio = remover->prox;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(remover);
    return 1;
}

void liberarFila(Fila *fila) {
    while (desenfileirar(fila, NULL)) {
    }
}

Jogador criarJogador(int id, const char *nome) {
    Jogador jogador;
    memset(&jogador, 0, sizeof(Jogador));
    jogador.id = id;
    strncpy(jogador.nome, nome, TAM_NOME - 1);
    return jogador;
}

Acao criarAcao(int id, const char *descricao) {
    Acao acao;
    memset(&acao, 0, sizeof(Acao));
    acao.id = id;
    strncpy(acao.descricao, descricao, TAM_DESCRICAO - 1);
    return acao;
}

#define ATENDIMENTO_CONCLUIDO 1
#define ATENDIMENTO_NAO_CONFIRMADO 0
#define ATENDIMENTO_FILA_VAZIA -1
#define ATENDIMENTO_ERRO -2

int atender(Fila *fila, Pilha *historico, int confirmado) {
    Jogador proximo;
    Acao registro;
    char descricao[TAM_DESCRICAO];

    if (!frente(fila, &proximo)) {
        printf("Nenhum jogador aguardando atendimento.\n");
        return ATENDIMENTO_FILA_VAZIA;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);

    if (!confirmado) {
        printf("Atendimento nao confirmado. Jogador permanece na fila.\n");
        return ATENDIMENTO_NAO_CONFIRMADO;
    }

    snprintf(descricao, sizeof(descricao), "Atendeu: %s", proximo.nome);
    registro = criarAcao(proximo.id, descricao);
    if (!push(historico, registro)) {
        printf("Falha ao registrar a acao. Jogador permanece na fila.\n");
        return ATENDIMENTO_ERRO;
    }
    desenfileirar(fila, NULL);
    printf("Atendimento concluido: [%d] %s\n", proximo.id, proximo.nome);
    return ATENDIMENTO_CONCLUIDO;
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

void testarInversao(void) {
    Pilha pilha;
    Pilha original;
    int antes;
    int depois;

    printf("=== Teste: inversao ===\n");

    inicializar(&pilha);
    inverter(&pilha);
    printf("Pilha vazia invertida:\n");
    exibir(&pilha);

    push(&pilha, criarAcao(1, "Abrir chamado"));
    inverter(&pilha);
    printf("Um elemento invertido:\n");
    exibir(&pilha);
    liberar(&pilha);

    inicializar(&pilha);
    inicializar(&original);
    push(&pilha, criarAcao(1, "Abrir chamado"));
    push(&pilha, criarAcao(2, "Consultar cliente"));
    push(&pilha, criarAcao(3, "Registrar reclamacao"));
    push(&pilha, criarAcao(4, "Encaminhar ao suporte"));
    push(&original, criarAcao(1, "Abrir chamado"));
    push(&original, criarAcao(2, "Consultar cliente"));
    push(&original, criarAcao(3, "Registrar reclamacao"));
    push(&original, criarAcao(4, "Encaminhar ao suporte"));

    printf("Antes da inversao:\n");
    exibir(&pilha);
    antes = tamanho(&pilha);
    inverter(&pilha);
    depois = tamanho(&pilha);
    printf("Depois da inversao:\n");
    exibir(&pilha);
    printf("Tamanho antes: %d | depois: %d\n", antes, depois);

    inverter(&pilha);
    printf("Apos inverter duas vezes igual ao original: %s\n",
           pilhasIguais(&pilha, &original) ? "sim" : "nao");

    liberar(&pilha);
    liberar(&original);
    printf("\n");
}

void testarArquivoInexistente(void) {
    Pilha pilha;

    printf("=== Teste: arquivo inexistente ===\n");
    remove(ARQUIVO_HISTORICO);
    inicializar(&pilha);
    if (carregar(&pilha, ARQUIVO_HISTORICO)) {
        printf("Carga concluida. Pilha vazia: %s\n",
               estaVazia(&pilha) ? "sim" : "nao");
    } else {
        printf("Falha ao carregar.\n");
    }
    liberar(&pilha);
    printf("\n");
}

void testarArquivoPilhaVazia(void) {
    Pilha pilha;
    Pilha carregada;

    printf("=== Teste: salvar e carregar pilha vazia ===\n");
    inicializar(&pilha);
    inicializar(&carregada);
    if (!salvar(&pilha, ARQUIVO_HISTORICO)) {
        printf("Falha ao salvar.\n");
        return;
    }
    if (!carregar(&carregada, ARQUIVO_HISTORICO)) {
        printf("Falha ao carregar.\n");
        return;
    }
    printf("Pilha carregada vazia: %s\n", estaVazia(&carregada) ? "sim" : "nao");
    liberar(&pilha);
    liberar(&carregada);
    remove(ARQUIVO_HISTORICO);
    printf("\n");
}

void testarSalvarECarregar(void) {
    Pilha pilha;
    Pilha carregada;
    Pilha invertida;

    printf("=== Teste: salvar e carregar varios elementos ===\n");
    inicializar(&pilha);
    inicializar(&carregada);
    inicializar(&invertida);
    push(&pilha, criarAcao(1, "Abrir chamado"));
    push(&pilha, criarAcao(2, "Consultar cliente"));
    push(&pilha, criarAcao(3, "Registrar reclamacao"));
    push(&pilha, criarAcao(4, "Encaminhar ao suporte"));

    printf("Pilha salva:\n");
    exibir(&pilha);
    if (!salvar(&pilha, ARQUIVO_HISTORICO)) {
        printf("Falha ao salvar.\n");
        liberar(&pilha);
        return;
    }

    if (!lerArquivoParaPilha(&invertida, ARQUIVO_HISTORICO)) {
        printf("Falha ao ler.\n");
        liberar(&pilha);
        liberar(&invertida);
        return;
    }
    printf("Leitura direta com push (ordem invertida):\n");
    exibir(&invertida);

    if (!carregar(&carregada, ARQUIVO_HISTORICO)) {
        printf("Falha ao carregar.\n");
        liberar(&pilha);
        liberar(&invertida);
        return;
    }
    printf("Pilha carregada com ordem corrigida:\n");
    exibir(&carregada);
    printf("Tamanho salvo: %d | carregado: %d\n", tamanho(&pilha), tamanho(&carregada));
    printf("Ordem restaurada igual a salva: %s\n",
           pilhasIguais(&pilha, &carregada) ? "sim" : "nao");

    liberar(&pilha);
    liberar(&carregada);
    liberar(&invertida);
    remove(ARQUIVO_HISTORICO);
    printf("\n");
}

void testarArquivoTruncado(void) {
    Pilha carregada;
    Acao a1 = criarAcao(2, "Consultar cliente");
    Acao a2 = criarAcao(1, "Abrir chamado");
    Acao a3 = criarAcao(0, "Registro incompleto");
    FILE *arquivo = fopen(ARQUIVO_HISTORICO, "wb");

    printf("=== Teste: arquivo com ultimo registro incompleto ===\n");
    if (arquivo == NULL) {
        printf("Falha ao criar arquivo de teste.\n");
        return;
    }
    fwrite(&a1, sizeof(Acao), 1, arquivo);
    fwrite(&a2, sizeof(Acao), 1, arquivo);
    fwrite(&a3, sizeof(Acao) / 2, 1, arquivo);
    fclose(arquivo);

    inicializar(&carregada);
    if (carregar(&carregada, ARQUIVO_HISTORICO)) {
        printf("Registros completos carregados: %d\n", tamanho(&carregada));
        exibir(&carregada);
    } else {
        printf("Falha ao carregar.\n");
    }
    liberar(&carregada);
    remove(ARQUIVO_HISTORICO);
    printf("\n");
}

void testarFilaVazia(void) {
    Fila fila;
    Jogador removido;

    printf("=== Teste: fila vazia ===\n");
    inicializarFila(&fila);
    printf("Inicio nulo: %s | Fim nulo: %s\n",
           fila.inicio == NULL ? "sim" : "nao",
           fila.fim == NULL ? "sim" : "nao");
    printf("Esta vazia: %s\n", filaVazia(&fila) ? "sim" : "nao");
    printf("Tamanho: %d\n", tamanhoFila(&fila));
    exibirFila(&fila);
    if (desenfileirar(&fila, &removido)) {
        printf("Atendido: [%d] %s\n", removido.id, removido.nome);
    } else {
        printf("Desenfileirar falhou: nao havia jogador na fila.\n");
    }
    liberarFila(&fila);
    printf("\n");
}

void testarFilaUmElemento(void) {
    Fila fila;
    Jogador removido;

    printf("=== Teste: fila com um elemento ===\n");
    inicializarFila(&fila);
    enfileirar(&fila, criarJogador(1, "Ana"));
    printf("Inicio e fim iguais: %s\n", fila.inicio == fila.fim ? "sim" : "nao");
    printf("Tamanho: %d\n", tamanhoFila(&fila));
    exibirFila(&fila);

    if (desenfileirar(&fila, &removido)) {
        printf("Atendido: [%d] %s\n", removido.id, removido.nome);
    }
    printf("Inicio nulo: %s | Fim nulo: %s\n",
           fila.inicio == NULL ? "sim" : "nao",
           fila.fim == NULL ? "sim" : "nao");
    exibirFila(&fila);

    enfileirar(&fila, criarJogador(2, "Bruno"));
    printf("Apos nova insercao na fila esvaziada:\n");
    printf("Inicio e fim iguais: %s\n", fila.inicio == fila.fim ? "sim" : "nao");
    exibirFila(&fila);

    liberarFila(&fila);
    printf("\n");
}

void testarFilaVariosElementos(void) {
    Fila fila;
    Jogador removido;
    int antes;
    int depois;

    printf("=== Teste: fila com varios elementos ===\n");
    inicializarFila(&fila);
    enfileirar(&fila, criarJogador(1, "Ana"));
    enfileirar(&fila, criarJogador(2, "Bruno"));
    enfileirar(&fila, criarJogador(3, "Carla"));
    enfileirar(&fila, criarJogador(4, "Diego"));

    antes = tamanhoFila(&fila);
    exibirFila(&fila);
    depois = tamanhoFila(&fila);
    printf("Tamanho antes da exibicao: %d | depois: %d\n", antes, depois);
    printf("Fim da fila: [%d] %s\n", fila.fim->jogador.id, fila.fim->jogador.nome);

    if (desenfileirar(&fila, &removido)) {
        printf("Atendido: [%d] %s\n", removido.id, removido.nome);
    }
    if (desenfileirar(&fila, &removido)) {
        printf("Atendido: [%d] %s\n", removido.id, removido.nome);
    }
    exibirFila(&fila);

    enfileirar(&fila, criarJogador(5, "Elisa"));
    printf("Apos inserir Elisa:\n");
    exibirFila(&fila);
    printf("Fim da fila: [%d] %s\n", fila.fim->jogador.id, fila.fim->jogador.nome);

    while (desenfileirar(&fila, &removido)) {
        printf("Atendido: [%d] %s\n", removido.id, removido.nome);
    }
    printf("Inicio nulo: %s | Fim nulo: %s\n",
           fila.inicio == NULL ? "sim" : "nao",
           fila.fim == NULL ? "sim" : "nao");
    exibirFila(&fila);

    liberarFila(&fila);
    printf("\n");
}

void testarFrente(void) {
    Fila fila;
    Jogador copia;
    NoFila *inicioAntes;
    NoFila *fimAntes;
    int antes;
    int depois;

    printf("=== Teste: frente da fila ===\n");
    inicializarFila(&fila);
    if (frente(&fila, &copia)) {
        printf("Frente: [%d] %s\n", copia.id, copia.nome);
    } else {
        printf("Frente falhou: fila vazia.\n");
    }

    enfileirar(&fila, criarJogador(1, "Ana"));
    enfileirar(&fila, criarJogador(2, "Bruno"));
    enfileirar(&fila, criarJogador(3, "Carla"));

    inicioAntes = fila.inicio;
    fimAntes = fila.fim;
    antes = tamanhoFila(&fila);
    if (frente(&fila, &copia)) {
        printf("Frente: [%d] %s\n", copia.id, copia.nome);
    }
    depois = tamanhoFila(&fila);
    printf("Inicio inalterado: %s | Fim inalterado: %s\n",
           fila.inicio == inicioAntes ? "sim" : "nao",
           fila.fim == fimAntes ? "sim" : "nao");
    printf("Tamanho antes: %d | depois: %d\n", antes, depois);
    exibirFila(&fila);

    liberarFila(&fila);
    printf("\n");
}

void testarAtendimento(void) {
    Fila fila;
    Pilha historico;
    Acao topo;
    int resultado;

    printf("=== Teste: atendimento integrando fila e pilha ===\n");
    inicializarFila(&fila);
    inicializar(&historico);

    resultado = atender(&fila, &historico, 1);
    printf("Resultado com fila vazia: %d\n", resultado);
    printf("Pilha vazia: %s\n\n", estaVazia(&historico) ? "sim" : "nao");

    enfileirar(&fila, criarJogador(1, "Ana"));
    enfileirar(&fila, criarJogador(2, "Bruno"));
    enfileirar(&fila, criarJogador(3, "Carla"));
    printf("Fila inicial:\n");
    exibirFila(&fila);
    printf("\n");

    resultado = atender(&fila, &historico, 0);
    printf("Resultado sem confirmacao: %d\n", resultado);
    printf("Tamanho da fila: %d | Tamanho da pilha: %d\n\n",
           tamanhoFila(&fila), tamanho(&historico));

    resultado = atender(&fila, &historico, 1);
    printf("Resultado com confirmacao: %d\n", resultado);
    printf("Nova fila:\n");
    exibirFila(&fila);
    if (peek(&historico, &topo)) {
        printf("Novo topo da pilha: [%d] %s\n\n", topo.id, topo.descricao);
    }

    resultado = atender(&fila, &historico, 1);
    printf("Resultado com confirmacao: %d\n", resultado);
    printf("Nova fila:\n");
    exibirFila(&fila);
    if (peek(&historico, &topo)) {
        printf("Novo topo da pilha: [%d] %s\n\n", topo.id, topo.descricao);
    }

    printf("Historico completo:\n");
    exibir(&historico);

    liberarFila(&fila);
    liberar(&historico);
    printf("\n");
}

int main(void) {
    testarPilhaVazia();
    testarUmElemento();
    testarVariosElementos();
    testarInversao();
    testarArquivoInexistente();
    testarArquivoPilhaVazia();
    testarSalvarECarregar();
    testarArquivoTruncado();
    testarFilaVazia();
    testarFilaUmElemento();
    testarFilaVariosElementos();
    testarFrente();
    testarAtendimento();
    return 0;
}
