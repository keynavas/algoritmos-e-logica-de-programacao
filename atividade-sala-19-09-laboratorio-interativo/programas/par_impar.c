/* par_impar.c - Verifica se um numero e par ou impar usando %
 * Aluno: Yuri Navas Moreira - RGM 471063131 */
#include <stdio.h>

int main(void) {
    int numero;

    printf("Digite um numero inteiro: ");
    scanf("%d", &numero);

    /* O resto da divisao por 2 e 0 para pares e 1 (ou -1) para impares */
    printf("%d %% 2 = %d\n", numero, numero % 2);
    if (numero % 2 == 0) printf("%d e PAR\n", numero);
    else                 printf("%d e IMPAR\n", numero);
    return 0;
}
