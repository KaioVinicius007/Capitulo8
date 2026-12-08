#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>

#define TAM_DESCRICAO 50
#define ARQUIVO_FILA "fila.bin"
#define ARQUIVO_HISTORICO "historico.bin"
#define ARQUIVO_TESTE "teste_pilha.bin"
#define ARQUIVO_TESTE_FILA "teste_fila.bin"
#define ARQUIVO_TESTE_HISTORICO "teste_historico.bin"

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

int concluirAtendimento(Fila *fila, Pilha *historico, Jogador *atendido) {
    Jogador proximo;
    Acao registro;
    char descricao[TAM_DESCRICAO];

    if (!frente(fila, &proximo)) {
        return ATENDIMENTO_FILA_VAZIA;
    }
    snprintf(descricao, sizeof(descricao), "Atendeu: %s", proximo.nome);
    registro = criarAcao(proximo.id, descricao);
    if (!push(historico, registro)) {
        return ATENDIMENTO_ERRO;
    }
    desenfileirar(fila, NULL);
    if (atendido != NULL) {
        *atendido = proximo;
    }
    return ATENDIMENTO_CONCLUIDO;
}

int atender(Fila *fila, Pilha *historico, int confirmado) {
    Jogador proximo;
    Jogador atendido;
    int resultado;

    if (!frente(fila, &proximo)) {
        printf("Nenhum jogador aguardando atendimento.\n");
        return ATENDIMENTO_FILA_VAZIA;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);

    if (!confirmado) {
        printf("Atendimento nao confirmado. Jogador permanece na fila.\n");
        return ATENDIMENTO_NAO_CONFIRMADO;
    }

    resultado = concluirAtendimento(fila, historico, &atendido);
    if (resultado == ATENDIMENTO_CONCLUIDO) {
        printf("Atendimento concluido: [%d] %s\n", atendido.id, atendido.nome);
    } else {
        printf("Falha ao registrar a acao. Jogador permanece na fila.\n");
    }
    return resultado;
}

int salvarFila(const Fila *fila, const char *caminho) {
    FILE *arquivo = fopen(caminho, "wb");
    if (arquivo == NULL) {
        return 0;
    }
    for (const NoFila *atual = fila->inicio; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->jogador, sizeof(Jogador), 1, arquivo) != 1) {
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

int lerArquivoParaFila(Fila *destino, const char *caminho) {
    FILE *arquivo = fopen(caminho, "rb");
    Jogador jogador;
    int erro;

    if (arquivo == NULL) {
        return errno == ENOENT;
    }
    while (fread(&jogador, sizeof(Jogador), 1, arquivo) == 1) {
        jogador.nome[TAM_NOME - 1] = '\0';
        if (!enfileirar(destino, jogador)) {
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

int arquivoExiste(const char *caminho) {
    FILE *arquivo = fopen(caminho, "rb");
    if (arquivo == NULL) {
        return errno != ENOENT;
    }
    fclose(arquivo);
    return 1;
}

int filasIguais(const Fila *a, const Fila *b) {
    const NoFila *na = a->inicio;
    const NoFila *nb = b->inicio;
    while (na != NULL && nb != NULL) {
        if (na->jogador.id != nb->jogador.id ||
            strcmp(na->jogador.nome, nb->jogador.nome) != 0) {
            return 0;
        }
        na = na->prox;
        nb = nb->prox;
    }
    return na == NULL && nb == NULL;
}

int salvarEstado(const Fila *fila, const Pilha *historico,
                 const char *arquivoFila, const char *arquivoHistorico) {
    int fila_ok = salvarFila(fila, arquivoFila);
    int historico_ok = salvar(historico, arquivoHistorico);
    return fila_ok && historico_ok;
}

int carregarEstado(Fila *fila, Pilha *historico,
                   const char *arquivoFila, const char *arquivoHistorico) {
    Fila novaFila;
    Pilha novoHistorico;
    int temFila = arquivoExiste(arquivoFila);
    int temHistorico = arquivoExiste(arquivoHistorico);

    inicializarFila(&novaFila);
    inicializar(&novoHistorico);

    if (temFila && !lerArquivoParaFila(&novaFila, arquivoFila)) {
        liberarFila(&novaFila);
        return 0;
    }
    if (temHistorico && !lerArquivoParaPilha(&novoHistorico, arquivoHistorico)) {
        liberarFila(&novaFila);
        liberar(&novoHistorico);
        return 0;
    }

    if (temFila) {
        liberarFila(fila);
        *fila = novaFila;
        printf("Fila carregada: %d jogador(es).\n", tamanhoFila(fila));
    } else {
        printf("Arquivo da fila nao encontrado. Fila atual mantida.\n");
    }
    if (temHistorico) {
        inverter(&novoHistorico);
        liberar(historico);
        historico->topo = novoHistorico.topo;
        printf("Historico carregado: %d acao(oes).\n", tamanho(historico));
    } else {
        printf("Arquivo do historico nao encontrado. Historico atual mantido.\n");
    }
    return 1;
}

#define LEITURA_OK 1
#define LEITURA_EOF 0
#define LEITURA_INVALIDA -1
#define TAM_LINHA 128

int lerLinha(const char *mensagem, char *destino, size_t tamanhoDestino) {
    char *quebra;

    printf("%s", mensagem);
    fflush(stdout);
    if (fgets(destino, (int)tamanhoDestino, stdin) == NULL) {
        return LEITURA_EOF;
    }
    quebra = strpbrk(destino, "\r\n");
    if (quebra != NULL) {
        *quebra = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    return LEITURA_OK;
}

int lerInteiro(const char *mensagem, int *valor) {
    char linha[TAM_LINHA];
    char *fim;
    long numero;

    if (lerLinha(mensagem, linha, sizeof(linha)) == LEITURA_EOF) {
        return LEITURA_EOF;
    }
    errno = 0;
    numero = strtol(linha, &fim, 10);
    if (fim == linha || errno == ERANGE) {
        return LEITURA_INVALIDA;
    }
    while (*fim == ' ') {
        fim++;
    }
    if (*fim != '\0' || numero < 0 || numero > 9999) {
        return LEITURA_INVALIDA;
    }
    *valor = (int)numero;
    return LEITURA_OK;
}

int confirmar(const char *mensagem) {
    char linha[TAM_LINHA];

    for (;;) {
        if (lerLinha(mensagem, linha, sizeof(linha)) == LEITURA_EOF) {
            return -1;
        }
        for (int i = 0; linha[i] != '\0'; i++) {
            linha[i] = (char)tolower((unsigned char)linha[i]);
        }
        if (strcmp(linha, "s") == 0 || strcmp(linha, "sim") == 0) {
            return 1;
        }
        if (strcmp(linha, "n") == 0 || strcmp(linha, "nao") == 0) {
            return 0;
        }
        printf("Responda com s ou n.\n");
    }
}

int nomeVazio(const char *nome) {
    for (int i = 0; nome[i] != '\0'; i++) {
        if (!isspace((unsigned char)nome[i])) {
            return 0;
        }
    }
    return 1;
}

int proximoIdJogador(const Fila *fila, const Pilha *historico) {
    int maior = 0;
    for (const NoFila *atual = fila->inicio; atual != NULL; atual = atual->prox) {
        if (atual->jogador.id > maior) {
            maior = atual->jogador.id;
        }
    }
    for (const No *atual = historico->topo; atual != NULL; atual = atual->prox) {
        if (atual->acao.id > maior) {
            maior = atual->acao.id;
        }
    }
    return maior + 1;
}

void mostrarMenu(void) {
    printf("\n===== Gerenciador de atendimento =====\n");
    printf("1 - Cadastrar jogador\n");
    printf("2 - Consultar proximo jogador\n");
    printf("3 - Exibir fila\n");
    printf("4 - Atender proximo jogador\n");
    printf("5 - Auditar historico de atendimentos\n");
    printf("6 - Salvar estado\n");
    printf("7 - Carregar estado\n");
    printf("0 - Sair\n");
}

int acaoCadastrar(Fila *fila, const Pilha *historico) {
    char nome[TAM_LINHA];
    Jogador novo;

    if (lerLinha("Nome do jogador: ", nome, sizeof(nome)) == LEITURA_EOF) {
        return 0;
    }
    if (nomeVazio(nome)) {
        printf("O nome nao pode ser vazio.\n");
        return 1;
    }
    if (strlen(nome) >= TAM_NOME) {
        printf("Nome muito longo (maximo %d caracteres).\n", TAM_NOME - 1);
        return 1;
    }
    novo = criarJogador(proximoIdJogador(fila, historico), nome);
    if (!enfileirar(fila, novo)) {
        printf("Falha ao cadastrar: memoria insuficiente.\n");
        return 1;
    }
    printf("Jogador cadastrado: [%d] %s | Posicao na fila: %d\n",
           novo.id, novo.nome, tamanhoFila(fila));
    return 1;
}

void acaoConsultar(const Fila *fila) {
    Jogador proximo;
    if (!frente(fila, &proximo)) {
        printf("Nenhum jogador aguardando atendimento.\n");
        return;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);
}

void acaoExibirFila(const Fila *fila) {
    exibirFila(fila);
    printf("Jogadores aguardando: %d\n", tamanhoFila(fila));
}

int acaoAtender(Fila *fila, Pilha *historico) {
    Jogador proximo;
    Jogador atendido;
    int resposta;

    if (!frente(fila, &proximo)) {
        printf("Nenhum jogador aguardando atendimento.\n");
        return 1;
    }
    printf("Proximo jogador: [%d] %s\n", proximo.id, proximo.nome);
    resposta = confirmar("Confirmar atendimento? (s/n): ");
    if (resposta < 0) {
        return 0;
    }
    if (resposta == 0) {
        printf("Atendimento nao confirmado. Jogador permanece na fila.\n");
        return 1;
    }
    if (concluirAtendimento(fila, historico, &atendido) == ATENDIMENTO_CONCLUIDO) {
        printf("Atendimento concluido: [%d] %s\n", atendido.id, atendido.nome);
        printf("Jogadores aguardando: %d\n", tamanhoFila(fila));
    } else {
        printf("Falha ao registrar a acao. Jogador permanece na fila.\n");
    }
    return 1;
}

void acaoAuditar(const Pilha *historico) {
    printf("Atendimentos registrados: %d\n", tamanho(historico));
    exibir(historico);
}

void acaoSalvar(const Fila *fila, const Pilha *historico) {
    if (salvarEstado(fila, historico, ARQUIVO_FILA, ARQUIVO_HISTORICO)) {
        printf("Estado salvo: %d jogador(es) na fila e %d acao(oes) no historico.\n",
               tamanhoFila(fila), tamanho(historico));
    } else {
        printf("Falha ao salvar o estado.\n");
    }
}

int acaoCarregar(Fila *fila, Pilha *historico) {
    int resposta;

    if (!filaVazia(fila) || !estaVazia(historico)) {
        resposta = confirmar("Carregar substitui os dados atuais. Continuar? (s/n): ");
        if (resposta < 0) {
            return 0;
        }
        if (resposta == 0) {
            printf("Carregamento cancelado.\n");
            return 1;
        }
    }
    if (!carregarEstado(fila, historico, ARQUIVO_FILA, ARQUIVO_HISTORICO)) {
        printf("Falha ao carregar o estado. Dados atuais mantidos.\n");
    }
    return 1;
}

int encerrar(Fila *fila, Pilha *historico, int entradaEncerrada) {
    int salvarAgora = 1;
    int resposta;

    if (!entradaEncerrada) {
        resposta = confirmar("Salvar o estado antes de sair? (s/n): ");
        if (resposta < 0) {
            entradaEncerrada = 1;
        } else {
            salvarAgora = resposta;
        }
    }
    if (salvarAgora) {
        if (salvarEstado(fila, historico, ARQUIVO_FILA, ARQUIVO_HISTORICO)) {
            printf("Estado salvo: %d jogador(es) na fila e %d acao(oes) no historico.\n",
                   tamanhoFila(fila), tamanho(historico));
        } else {
            printf("Falha ao salvar o estado.\n");
            if (!entradaEncerrada) {
                resposta = confirmar("Sair mesmo assim? (s/n): ");
                if (resposta == 0) {
                    return 0;
                }
            }
        }
    }
    liberarFila(fila);
    liberar(historico);
    printf("Memoria liberada. Ate logo.\n");
    return 1;
}

int executarMenu(void) {
    Fila fila;
    Pilha historico;
    int opcao;
    int status;
    int continuar;

    inicializarFila(&fila);
    inicializar(&historico);

    printf("Carregando estado salvo...\n");
    if (!carregarEstado(&fila, &historico, ARQUIVO_FILA, ARQUIVO_HISTORICO)) {
        printf("Falha ao ler os arquivos salvos. Iniciando com fila e historico vazios.\n");
    }

    for (;;) {
        mostrarMenu();
        status = lerInteiro("Opcao: ", &opcao);
        if (status == LEITURA_EOF) {
            printf("\nEntrada encerrada.\n");
            break;
        }
        if (status == LEITURA_INVALIDA) {
            printf("Opcao invalida.\n");
            continue;
        }
        continuar = 1;
        switch (opcao) {
            case 1:
                continuar = acaoCadastrar(&fila, &historico);
                break;
            case 2:
                acaoConsultar(&fila);
                break;
            case 3:
                acaoExibirFila(&fila);
                break;
            case 4:
                continuar = acaoAtender(&fila, &historico);
                break;
            case 5:
                acaoAuditar(&historico);
                break;
            case 6:
                acaoSalvar(&fila, &historico);
                break;
            case 7:
                continuar = acaoCarregar(&fila, &historico);
                break;
            case 0:
                if (encerrar(&fila, &historico, 0)) {
                    return 0;
                }
                break;
            default:
                printf("Opcao invalida.\n");
                break;
        }
        if (!continuar) {
            printf("\nEntrada encerrada.\n");
            break;
        }
    }

    encerrar(&fila, &historico, 1);
    return 0;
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
    remove(ARQUIVO_TESTE);
    inicializar(&pilha);
    if (carregar(&pilha, ARQUIVO_TESTE)) {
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
    if (!salvar(&pilha, ARQUIVO_TESTE)) {
        printf("Falha ao salvar.\n");
        return;
    }
    if (!carregar(&carregada, ARQUIVO_TESTE)) {
        printf("Falha ao carregar.\n");
        return;
    }
    printf("Pilha carregada vazia: %s\n", estaVazia(&carregada) ? "sim" : "nao");
    liberar(&pilha);
    liberar(&carregada);
    remove(ARQUIVO_TESTE);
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
    if (!salvar(&pilha, ARQUIVO_TESTE)) {
        printf("Falha ao salvar.\n");
        liberar(&pilha);
        return;
    }

    if (!lerArquivoParaPilha(&invertida, ARQUIVO_TESTE)) {
        printf("Falha ao ler.\n");
        liberar(&pilha);
        liberar(&invertida);
        return;
    }
    printf("Leitura direta com push (ordem invertida):\n");
    exibir(&invertida);

    if (!carregar(&carregada, ARQUIVO_TESTE)) {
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
    remove(ARQUIVO_TESTE);
    printf("\n");
}

void testarArquivoTruncado(void) {
    Pilha carregada;
    Acao a1 = criarAcao(2, "Consultar cliente");
    Acao a2 = criarAcao(1, "Abrir chamado");
    Acao a3 = criarAcao(0, "Registro incompleto");
    FILE *arquivo = fopen(ARQUIVO_TESTE, "wb");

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
    if (carregar(&carregada, ARQUIVO_TESTE)) {
        printf("Registros completos carregados: %d\n", tamanho(&carregada));
        exibir(&carregada);
    } else {
        printf("Falha ao carregar.\n");
    }
    liberar(&carregada);
    remove(ARQUIVO_TESTE);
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

void testarPersistenciaEstado(void) {
    Fila fila;
    Fila restaurada;
    Pilha historico;
    Pilha historicoRestaurado;
    Jogador atendido;
    int antes;
    int depois;

    printf("=== Teste: persistencia da fila e do historico ===\n");
    remove(ARQUIVO_TESTE_FILA);
    remove(ARQUIVO_TESTE_HISTORICO);
    inicializarFila(&fila);
    inicializar(&historico);
    inicializarFila(&restaurada);
    inicializar(&historicoRestaurado);

    enfileirar(&fila, criarJogador(1, "Ana"));
    enfileirar(&fila, criarJogador(2, "Bruno"));
    enfileirar(&fila, criarJogador(3, "Carla"));
    enfileirar(&fila, criarJogador(4, "Diego"));
    concluirAtendimento(&fila, &historico, &atendido);

    printf("Fila a salvar:\n");
    exibirFila(&fila);
    printf("Historico a salvar:\n");
    exibir(&historico);

    enfileirar(&restaurada, criarJogador(99, "Temporario"));
    printf("Carregando sem arquivos existentes (fila atual deve ser mantida):\n");
    if (!carregarEstado(&restaurada, &historicoRestaurado,
                        ARQUIVO_TESTE_FILA, ARQUIVO_TESTE_HISTORICO)) {
        printf("Falha ao carregar.\n");
    }
    printf("Tamanho da fila atual: %d\n", tamanhoFila(&restaurada));

    if (!salvarEstado(&fila, &historico, ARQUIVO_TESTE_FILA, ARQUIVO_TESTE_HISTORICO)) {
        printf("Falha ao salvar.\n");
        liberarFila(&fila);
        liberar(&historico);
        liberarFila(&restaurada);
        liberar(&historicoRestaurado);
        return;
    }

    printf("Primeiro carregamento:\n");
    if (!carregarEstado(&restaurada, &historicoRestaurado,
                        ARQUIVO_TESTE_FILA, ARQUIVO_TESTE_HISTORICO)) {
        printf("Falha ao carregar.\n");
    }
    printf("Fila restaurada:\n");
    exibirFila(&restaurada);
    printf("Historico restaurado:\n");
    exibir(&historicoRestaurado);
    printf("Fila igual a salva: %s\n", filasIguais(&fila, &restaurada) ? "sim" : "nao");
    printf("Historico igual ao salvo: %s\n",
           pilhasIguais(&historico, &historicoRestaurado) ? "sim" : "nao");

    antes = tamanhoFila(&restaurada);
    printf("Segundo carregamento:\n");
    if (!carregarEstado(&restaurada, &historicoRestaurado,
                        ARQUIVO_TESTE_FILA, ARQUIVO_TESTE_HISTORICO)) {
        printf("Falha ao carregar.\n");
    }
    depois = tamanhoFila(&restaurada);
    printf("Tamanho da fila antes: %d | depois: %d\n", antes, depois);
    printf("Fila ainda igual a salva: %s\n", filasIguais(&fila, &restaurada) ? "sim" : "nao");

    liberarFila(&fila);
    liberar(&historico);
    liberarFila(&restaurada);
    liberar(&historicoRestaurado);
    remove(ARQUIVO_TESTE_FILA);
    remove(ARQUIVO_TESTE_HISTORICO);
    printf("\n");
}

void executarTestes(void) {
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
    testarPersistenciaEstado();
}

int main(int argc, char *argv[]) {
    if (argc > 1 && strcmp(argv[1], "--testes") == 0) {
        executarTestes();
        return 0;
    }
    return executarMenu();
}
