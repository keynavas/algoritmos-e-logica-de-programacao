/* precedencia.c - Precedencia, operadores relacionais e logicos
 * Aluno: Yuri Navas Moreira - RGM 471063131 */
#include <stdio.h>

int main(void) {
    int a = 5, b = 3, c = 2;

    printf("2 + 3 * 4        = %d\n", 2 + 3 * 4);
    printf("(2 + 3) * 4      = %d\n", (2 + 3) * 4);
    printf("10 - 4 - 3       = %d\n", 10 - 4 - 3);   /* da esquerda p/ direita */
    printf("10 / 3 * 3       = %d\n", 10 / 3 * 3);

    /* Relacionais devolvem 1 (verdadeiro) ou 0 (falso) */
    printf("\na > b  = %d\n", a > b);
    printf("a == b = %d\n", a == b);
    printf("a != b = %d\n", a != b);

    /* Logicos */
    printf("\n(a > b) && (b > c) = %d\n", (a > b) && (b > c));
    printf("(a < b) || (b > c) = %d\n", (a < b) || (b > c));
    printf("!(a > b)           = %d\n", !(a > b));

    /* Expressao rastreada no relatorio: a + b * c > 10 && !(a == b) || c % 2
       Os parenteses abaixo so deixam explicita a ordem que o C ja seguiria
       (o gcc avisa quando && e || aparecem juntos sem parenteses). */
    printf("\na + b * c > 10 && !(a == b) || c %% 2 = %d\n",
           ((a + b * c > 10) && !(a == b)) || (c % 2));

    /* Expressao rastreada na Aula 07 */
    printf("2 + 3 * 4 > 10 && !(5 == 5 - 1) = %d\n", 2 + 3 * 4 > 10 && !(5 == 5 - 1));

    /* Curto-circuito: com x = 0, a divisao y / x nunca e executada */
    {
        int x = 0, y = 10;
        printf("x != 0 && y / x > 1 = %d (sem divisao por zero)\n", x != 0 && y / x > 1);
    }
    return 0;
}
