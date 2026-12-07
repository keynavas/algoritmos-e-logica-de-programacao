/*
 * ============================================================
 *  ATIVIDADE 1 - CAIXA ELETRONICO (ATM SIMPLIFICADO)
 * ============================================================
 *  Integrantes do grupo:
 *    - Nome Completo 1 - RA 000000
 *    - Nome Completo 2 - RA 000000
 *    - Nome Completo 3 - RA 000000
 *
 *  O programa simula um caixa eletronico com notas de
 *  R$ 100, 50, 20, 10 e 5. Para cada saque ele:
 *    1. valida o valor (positivo, multiplo de 5, ate o saldo);
 *    2. calcula a menor quantidade de notas usando
 *       divisao inteira (/) e resto (%);
 *    3. mostra as notas entregues e atualiza o saldo.
 *
 *  Compilar: gcc -Wall -o caixa caixa.c
 *  Executar: ./caixa
 * ============================================================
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
