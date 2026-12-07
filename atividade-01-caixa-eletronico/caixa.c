/*
 * ======================================================================
 *  ATIVIDADE 1 - CAIXA ELETRONICO (ATM SIMPLIFICADO)
 * ======================================================================
 *  Aluno : Yuri Navas Moreira - RGM 471063131
 *  GitHub: https://github.com/keynavas/algoritmos-e-logica-de-programacao/tree/main/atividade-01-caixa-eletronico
 *
 *  Compilar: gcc -Wall -o caixa atividade1_caixa_eletronico.c
 *  Executar: ./caixa        (no Windows: caixa.exe)
 *
 *  O programa simula um caixa com notas de R$ 100, 50, 20, 10 e 5.
 *  Saldo inicial da conta: R$ 1000. Aceita varios saques seguidos.
 *
 * ----------------------------------------------------------------------
 *  PASSO 1 - PSEUDOCODIGO
 * ----------------------------------------------------------------------
 *  ALGORITMO CaixaEletronico
 *  VAR saldo, saque, resto, n100, n50, n20, n10, n5 : INTEIRO
 *      continuar : CARACTERE
 *  INICIO
 *      saldo <- 1000
 *      continuar <- 'S'
 *      ENQUANTO continuar = 'S' FACA
 *          ESCREVA "Saldo atual: ", saldo
 *          ESCREVA "Digite o valor do saque: "
 *          LEIA saque
 *          SE saque <= 0 ENTAO
 *              ESCREVA "Erro: o valor deve ser maior que zero"
 *          SENAO SE saque MOD 5 <> 0 ENTAO
 *              ESCREVA "Erro: o valor deve ser multiplo de 5"
 *          SENAO SE saque > saldo ENTAO
 *              ESCREVA "Erro: saldo insuficiente"
 *          SENAO
 *              resto <- saque
 *              n100 <- resto DIV 100    resto <- resto MOD 100
 *              n50  <- resto DIV 50     resto <- resto MOD 50
 *              n20  <- resto DIV 20     resto <- resto MOD 20
 *              n10  <- resto DIV 10     resto <- resto MOD 10
 *              n5   <- resto DIV 5
 *              ESCREVA as quantidades de cada nota
 *              saldo <- saldo - saque
 *              ESCREVA "Novo saldo: ", saldo
 *          FIMSE
 *          ESCREVA "Deseja fazer outro saque? (S/N)"
 *          LEIA continuar
 *      FIMENQUANTO
 *  FIMALGORITMO
 *
 * ----------------------------------------------------------------------
 *  PASSO 2 - VARIAVEIS
 * ----------------------------------------------------------------------
 *  saldo      int   dinheiro disponivel na conta (comeca em 1000)
 *  saque      int   valor que o usuario quer sacar
 *  resto      int   quanto ainda falta distribuir em notas
 *  n100..n5   int   quantidade de cada nota entregue
 *  continuar  char  resposta S/N que controla a repeticao
 *  (Tudo inteiro: o caixa so trabalha com notas, sem centavos.)
 *
 * ----------------------------------------------------------------------
 *  EXEMPLO DO ENUNCIADO: R$ 285 (DIV e MOD)
 * ----------------------------------------------------------------------
 *  285 / 100 = 2  sobra 85 | 85 / 50 = 1  sobra 35 | 35 / 20 = 1  sobra 15
 *  15 / 10 = 1  sobra 5    | 5 / 5 = 1    sobra 0
 *  Resultado: 2x100 + 1x50 + 1x20 + 1x10 + 1x5 = 285
 *
 * ----------------------------------------------------------------------
 *  TESTES REALIZADOS (em sequencia, saldo inicial R$ 1000)
 * ----------------------------------------------------------------------
 *  Entrada | Saldo antes | Resultado obtido                        | OK
 *  --------+-------------+-----------------------------------------+---
 *    50    |    1000     | 1 x R$50 - novo saldo 950               | sim
 *    95    |     950     | 1 x 50, 2 x 20, 1 x 5 - novo saldo 855  | sim
 *   123    |     855     | Erro: valor deve ser multiplo de 5      | sim
 *  1005    |     855     | Erro: saldo insuficiente (R$ 855)       | sim
 *   285    |     855     | 2x100 1x50 1x20 1x10 1x5 - saldo 570    | sim
 *     0    |     570     | Erro: valor deve ser maior que zero     | sim
 *   -10    |     570     | Erro: valor deve ser maior que zero     | sim
 *  Obs.: 1005 tambem e recusado com saldo cheio (1000): e multiplo
 *  de 5, mas passa do saldo.
 * ======================================================================
 */

#include <stdio.h>

#define SALDO_INICIAL 1000

int main(void) {
    /* ---------- Declaracao de variaveis ---------- */
    int saldo = SALDO_INICIAL;  /* dinheiro disponivel na conta (R$)      */
    int saque;                  /* valor que o usuario quer sacar (R$)    */
    int resto;                  /* quanto ainda falta distribuir em notas */
    int n100, n50, n20, n10, n5;/* quantidade de cada nota                */
    char continuar = 'S';       /* controla se o usuario faz outro saque  */

    printf("=====================================\n");
    printf("     CAIXA ELETRONICO SIMPLIFICADO\n");
    printf("=====================================\n");
    printf("Notas disponiveis: R$ 100, 50, 20, 10 e 5\n");

    while (continuar == 'S' || continuar == 's') {

        /* ---------- Entrada ---------- */
        printf("\nSaldo atual: R$ %d\n", saldo);
        printf("Digite o valor do saque: R$ ");
        if (scanf("%d", &saque) != 1) {
            printf("Erro: digite apenas numeros inteiros.\n");
            break;                      /* entrada invalida encerra o programa */
        }

        /* ---------- Validacoes ---------- */
        if (saque <= 0) {
            printf("Erro: o valor do saque deve ser maior que zero.\n");
        }
        else if (saque % 5 != 0) {
            printf("Erro: o valor deve ser multiplo de 5 (menor nota e R$ 5).\n");
        }
        else if (saque > saldo) {
            printf("Erro: saldo insuficiente. Seu saldo e R$ %d.\n", saldo);
        }
        else {
            /* ---------- Calculo das notas (DIV e MOD) ---------- */
            resto = saque;

            n100  = resto / 100;   /* quantas notas de 100 cabem    */
            resto = resto % 100;   /* o que sobra para as proximas  */

            n50   = resto / 50;
            resto = resto % 50;

            n20   = resto / 20;
            resto = resto % 20;

            n10   = resto / 10;
            resto = resto % 10;

            n5    = resto / 5;     /* resto final sempre e 0, pois o saque e multiplo de 5 */

            /* ---------- Saida ---------- */
            printf("\nSaque de R$ %d autorizado. Notas entregues:\n", saque);
            if (n100 > 0) printf("  %d nota(s) de R$ 100\n", n100);
            if (n50  > 0) printf("  %d nota(s) de R$ 50\n",  n50);
            if (n20  > 0) printf("  %d nota(s) de R$ 20\n",  n20);
            if (n10  > 0) printf("  %d nota(s) de R$ 10\n",  n10);
            if (n5   > 0) printf("  %d nota(s) de R$ 5\n",   n5);

            saldo = saldo - saque;          /* atualiza o saldo */
            printf("Novo saldo: R$ %d\n", saldo);
        }

        /* ---------- Repeticao ---------- */
        printf("\nDeseja fazer outro saque? (S/N): ");
        scanf(" %c", &continuar);
    }

    printf("\nObrigado por usar o caixa eletronico!\n");
    return 0;
}
