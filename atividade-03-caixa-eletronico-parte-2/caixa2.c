/*
 * ============================================================
 *  ATIVIDADE 3 - CAIXA ELETRONICO (ATM) - PARTE 2
 * ============================================================
 *  Integrantes do grupo:
 *    - Nome Completo 1 - RA 000000
 *    - Nome Completo 2 - RA 000000
 *    - Nome Completo 3 - RA 000000
 *
 *  Continuacao da Atividade 1, agora com:
 *    - menu em laco (do-while + switch/case);
 *    - saldo da CONTA separado do ESTOQUE de notas do caixa;
 *    - funcoes com prototipos e passagem por referencia (ponteiros);
 *    - historico de saques em struct, gravado e lido de arquivo;
 *    - historico ordenado com Bubble Sort;
 *    - total sacado calculado com recursividade.
 *
 *  Arquivos de dados (criados automaticamente na 1a execucao):
 *    conta.txt     -> saldo da conta
 *    notas.txt     -> quantidade de cada nota no caixa
 *    historico.txt -> todos os saques realizados
 *
 *  Compilar: gcc -Wall -o caixa2 caixa2.c
 *  Executar: ./caixa2
 * ============================================================
 */

#include <stdio.h>
#include <string.h>
#include <time.h>

/* ---------- Constantes ---------- */
#define QTD_TIPOS       5       /* tipos de nota: 100, 50, 20, 10, 5   */
#define MAX_SAQUES      100     /* tamanho maximo do historico          */
#define SALDO_INICIAL   1000    /* saldo da conta na primeira execucao  */
#define ESTOQUE_INICIAL 10      /* notas de cada tipo no caixa vazio    */

#define ARQ_CONTA     "conta.txt"
#define ARQ_NOTAS     "notas.txt"
#define ARQ_HISTORICO "historico.txt"

/* Valores das notas, da maior para a menor */
const int VALOR_NOTA[QTD_TIPOS] = {100, 50, 20, 10, 5};

/* ---------- Estrutura de um saque ---------- */
typedef struct {
    int  numero;                /* ordem em que o saque foi feito     */
    int  valor;                 /* valor sacado (R$)                  */
    int  notas[QTD_TIPOS];      /* quantas notas de cada tipo saiu    */
    char data[20];              /* data e hora: dd/mm/aaaa hh:mm      */
} Saque;

/* ---------- Prototipos ---------- */
void carregar_dados(int *saldo, int estoque[], Saque historico[], int *total_saques);
void salvar_conta(int saldo);
void salvar_notas(const int estoque[]);
void salvar_historico(const Saque historico[], int total_saques);

void mostrar_menu(void);
void consultar_saldo(int saldo, const int estoque[]);
void realizar_saque(int *saldo, int estoque[], Saque historico[], int *total_saques);
int  validar_saque(int valor, int saldo);
int  distribuir_notas(int valor, int indice, const int estoque[], int notas[]);
void mostrar_historico(const Saque historico[], int total_saques);
void ordenar_por_valor(Saque vetor[], int n);
void trocar(Saque *a, Saque *b);
int  total_sacado(const Saque historico[], int n);
void limpar_entrada(void);

/* ============================================================ */

int main(void) {
    int   saldo;                       /* saldo da conta do cliente  */
    int   estoque[QTD_TIPOS];          /* notas disponiveis no caixa */
    Saque historico[MAX_SAQUES];       /* saques ja realizados       */
    int   total_saques = 0;
    int   opcao;

    carregar_dados(&saldo, estoque, historico, &total_saques);

    printf("=========================================\n");
    printf("   CAIXA ELETRONICO - PARTE 2\n");
    printf("=========================================\n");

    /* Menu em laco: repete ate o usuario escolher 0 */
    do {
        mostrar_menu();
        if (scanf("%d", &opcao) != 1) {   /* letra digitada no lugar de numero */
            limpar_entrada();
            opcao = -1;
        }

        switch (opcao) {
            case 1: consultar_saldo(saldo, estoque);                               break;
            case 2: realizar_saque(&saldo, estoque, historico, &total_saques);     break;
            case 3: mostrar_historico(historico, total_saques);                    break;
            case 0: printf("\nDados salvos. Obrigado por usar o caixa!\n");         break;
            default: printf("\nOpcao invalida. Escolha 0, 1, 2 ou 3.\n");
        }
    } while (opcao != 0);

    return 0;
}

/* ---------- Menu ---------- */
void mostrar_menu(void) {
    printf("\n-------------- MENU --------------\n");
    printf("  1 - Consultar saldo\n");
    printf("  2 - Realizar saque\n");
    printf("  3 - Historico de saques\n");
    printf("  0 - Sair\n");
    printf("Opcao: ");
}

/* Descarta o resto da linha digitada (evita laco infinito no scanf) */
void limpar_entrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* ---------- Arquivos ---------- */

/*
 * Le saldo, estoque e historico dos arquivos. Se algum arquivo nao
 * existir (primeira execucao), usa os valores iniciais e cria o arquivo.
 */
void carregar_dados(int *saldo, int estoque[], Saque historico[], int *total_saques) {
    FILE *f;
    int i;
    Saque s;

    /* Saldo da conta */
    f = fopen(ARQ_CONTA, "r");
    if (f == NULL || fscanf(f, "%d", saldo) != 1) {
        *saldo = SALDO_INICIAL;
        salvar_conta(*saldo);
    }
    if (f != NULL) fclose(f);

    /* Estoque de notas */
    f = fopen(ARQ_NOTAS, "r");
    if (f == NULL) {
        for (i = 0; i < QTD_TIPOS; i++) estoque[i] = ESTOQUE_INICIAL;
        salvar_notas(estoque);
    } else {
        for (i = 0; i < QTD_TIPOS; i++)
            if (fscanf(f, "%*d %d", &estoque[i]) != 1) estoque[i] = ESTOQUE_INICIAL;
        fclose(f);
    }

    /* Historico: uma linha por saque */
    *total_saques = 0;
    f = fopen(ARQ_HISTORICO, "r");
    if (f == NULL) return;              /* ainda nao ha saques: tudo bem */

    while (*total_saques < MAX_SAQUES &&
           fscanf(f, "%d %d %d %d %d %d %d %19[^\n]",
                  &s.numero, &s.valor,
                  &s.notas[0], &s.notas[1], &s.notas[2], &s.notas[3], &s.notas[4],
                  s.data) == 8) {
        historico[(*total_saques)++] = s;
    }
    fclose(f);
}

void salvar_conta(int saldo) {
    FILE *f = fopen(ARQ_CONTA, "w");
    if (f == NULL) {
        printf("Aviso: nao foi possivel gravar %s.\n", ARQ_CONTA);
        return;
    }
    fprintf(f, "%d\n", saldo);
    fclose(f);
}

void salvar_notas(const int estoque[]) {
    int i;
    FILE *f = fopen(ARQ_NOTAS, "w");
    if (f == NULL) {
        printf("Aviso: nao foi possivel gravar %s.\n", ARQ_NOTAS);
        return;
    }
    for (i = 0; i < QTD_TIPOS; i++)
        fprintf(f, "%d %d\n", VALOR_NOTA[i], estoque[i]);   /* "nota quantidade" */
    fclose(f);
}

void salvar_historico(const Saque historico[], int total_saques) {
    int i;
    FILE *f = fopen(ARQ_HISTORICO, "w");
    if (f == NULL) {
        printf("Aviso: nao foi possivel gravar %s.\n", ARQ_HISTORICO);
        return;
    }
    for (i = 0; i < total_saques; i++)
        fprintf(f, "%d %d %d %d %d %d %d %s\n",
                historico[i].numero, historico[i].valor,
                historico[i].notas[0], historico[i].notas[1], historico[i].notas[2],
                historico[i].notas[3], historico[i].notas[4], historico[i].data);
    fclose(f);
}

/* ---------- Opcao 1: saldo ---------- */
void consultar_saldo(int saldo, const int estoque[]) {
    int i, total_caixa = 0;

    printf("\nSaldo da sua conta: R$ %d\n", saldo);
    printf("Notas disponiveis no caixa:\n");
    for (i = 0; i < QTD_TIPOS; i++) {
        printf("  R$ %3d: %d nota(s)\n", VALOR_NOTA[i], estoque[i]);
        total_caixa += VALOR_NOTA[i] * estoque[i];
    }
    printf("Total em dinheiro no caixa: R$ %d\n", total_caixa);
}

/* ---------- Opcao 2: saque ---------- */

/*
 * Valida o valor pedido. Retorna 1 se puder seguir, 0 se houver erro
 * (e ja mostra a mensagem do erro).
 */
int validar_saque(int valor, int saldo) {
    if (valor <= 0) {
        printf("Erro: o valor do saque deve ser maior que zero.\n");
        return 0;
    }
    if (valor % 5 != 0) {
        printf("Erro: o valor deve ser multiplo de 5 (menor nota e R$ 5).\n");
        return 0;
    }
    if (valor > saldo) {
        printf("Erro: saldo insuficiente. Seu saldo e R$ %d.\n", saldo);
        return 0;
    }
    return 1;
}

/*
 * Distribui 'valor' em notas a partir do tipo 'indice', respeitando o
 * estoque. Funcao RECURSIVA: tenta usar o maximo possivel da nota atual
 * e, se o restante nao fechar com as notas menores, tenta com uma a menos.
 * Assim, mesmo sem notas de 50, um saque de 60 sai como 3 x R$ 20.
 * Retorna 1 se encontrou uma combinacao (preenchida em notas[]), 0 se nao.
 */
int distribuir_notas(int valor, int indice, const int estoque[], int notas[]) {
    int qtd;

    if (valor == 0) {                         /* caso base: tudo distribuido */
        for (; indice < QTD_TIPOS; indice++) notas[indice] = 0;
        return 1;
    }
    if (indice == QTD_TIPOS) return 0;        /* acabaram os tipos de nota   */

    qtd = valor / VALOR_NOTA[indice];         /* DIV: maximo que cabe        */
    if (qtd > estoque[indice]) qtd = estoque[indice];

    for (; qtd >= 0; qtd--) {
        notas[indice] = qtd;
        if (distribuir_notas(valor - qtd * VALOR_NOTA[indice], indice + 1, estoque, notas))
            return 1;
    }
    return 0;
}

/*
 * Le o valor, valida, distribui as notas e, se der certo, atualiza o
 * saldo e o estoque POR REFERENCIA e registra o saque no historico.
 */
void realizar_saque(int *saldo, int estoque[], Saque historico[], int *total_saques) {
    int valor, i;
    int notas[QTD_TIPOS];
    Saque novo;
    time_t agora;

    printf("\nDigite o valor do saque: R$ ");
    if (scanf("%d", &valor) != 1) {
        limpar_entrada();
        printf("Erro: digite apenas numeros inteiros.\n");
        return;
    }

    if (!validar_saque(valor, *saldo)) return;

    if (!distribuir_notas(valor, 0, estoque, notas)) {
        printf("Erro: o caixa nao tem notas suficientes para R$ %d.\n", valor);
        return;
    }
    if (*total_saques >= MAX_SAQUES) {
        printf("Erro: historico cheio (%d saques).\n", MAX_SAQUES);
        return;
    }

    /* Mostra as notas e atualiza o estoque */
    printf("\nSaque de R$ %d autorizado. Notas entregues:\n", valor);
    for (i = 0; i < QTD_TIPOS; i++) {
        if (notas[i] > 0) printf("  %d nota(s) de R$ %d\n", notas[i], VALOR_NOTA[i]);
        estoque[i] -= notas[i];
    }

    *saldo -= valor;                    /* altera o saldo do main via ponteiro */
    printf("Novo saldo: R$ %d\n", *saldo);

    /* Registra no historico */
    novo.numero = *total_saques + 1;
    novo.valor  = valor;
    for (i = 0; i < QTD_TIPOS; i++) novo.notas[i] = notas[i];
    agora = time(NULL);
    strftime(novo.data, sizeof novo.data, "%d/%m/%Y %H:%M", localtime(&agora));
    historico[(*total_saques)++] = novo;

    /* Grava tudo para manter os dados na proxima execucao */
    salvar_conta(*saldo);
    salvar_notas(estoque);
    salvar_historico(historico, *total_saques);
}

/* ---------- Opcao 3: historico ---------- */

void trocar(Saque *a, Saque *b) {
    Saque aux = *a;
    *a = *b;
    *b = aux;
}

/* Bubble Sort: ordena do MAIOR para o MENOR valor */
void ordenar_por_valor(Saque vetor[], int n) {
    int i, j, trocou;
    for (i = 0; i < n - 1; i++) {
        trocou = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (vetor[j].valor < vetor[j + 1].valor) {
                trocar(&vetor[j], &vetor[j + 1]);
                trocou = 1;
            }
        }
        if (!trocou) break;             /* ja esta ordenado: para antes */
    }
}

/* Soma recursiva dos valores sacados */
int total_sacado(const Saque historico[], int n) {
    if (n == 0) return 0;                                   /* caso base */
    return historico[n - 1].valor + total_sacado(historico, n - 1);
}

void mostrar_historico(const Saque historico[], int total_saques) {
    Saque copia[MAX_SAQUES];
    int i, j;

    if (total_saques == 0) {
        printf("\nNenhum saque realizado ainda.\n");
        return;
    }

    /* Ordena uma COPIA para nao alterar a ordem original do arquivo */
    for (i = 0; i < total_saques; i++) copia[i] = historico[i];
    ordenar_por_valor(copia, total_saques);

    printf("\nHISTORICO DE SAQUES (do maior para o menor valor)\n");
    printf("  N.  | Data             | Valor   | Notas\n");
    printf("------+------------------+---------+---------------------------\n");
    for (i = 0; i < total_saques; i++) {
        printf("  %3d | %-16s | R$ %4d |", copia[i].numero, copia[i].data, copia[i].valor);
        for (j = 0; j < QTD_TIPOS; j++)
            if (copia[i].notas[j] > 0)
                printf(" %dx%d", copia[i].notas[j], VALOR_NOTA[j]);
        printf("\n");
    }
    printf("\nQuantidade de saques: %d\n", total_saques);
    printf("Total sacado: R$ %d\n", total_sacado(historico, total_saques));
}
