/* celsius_fahrenheit.c - Converte graus Celsius em Fahrenheit
 * Aluno: Yuri Navas Moreira - RGM 471063131 */
#include <stdio.h>

int main(void) {
    float celsius, fahrenheit;

    printf("Temperatura em Celsius: ");
    scanf("%f", &celsius);

    fahrenheit = celsius * 9 / 5 + 32;   /* F = C x 9/5 + 32 */
    /* Se fosse  celsius * (9 / 5) + 32, a divisao 9/5 seria INTEIRA (= 1)
       e o resultado sairia errado. */

    printf("%.1f C = %.1f F\n", celsius, fahrenheit);
    printf("Versao errada com 9/5 inteiro: %.1f F\n", celsius * (9 / 5) + 32);
    return 0;
}
