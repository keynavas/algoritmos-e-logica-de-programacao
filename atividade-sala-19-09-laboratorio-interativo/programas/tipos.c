/* tipos.c - Tipos de dados, truncamento e divisao inteira x real
 * Aluno: Yuri Navas Moreira - RGM 471063131 */
#include <stdio.h>

int main(void) {
    int    idade  = 20;          /* numero inteiro, sem casas decimais      */
    float  altura = 1.75f;       /* real com ~7 digitos de precisao         */
    double pi     = 3.141592653589793; /* real com ~15 digitos de precisao  */
    char   letra  = 'A';         /* um unico caractere (guardado como numero) */
    int    truncado;
    float  resultado;

    printf("int    idade  = %d\n", idade);
    printf("float  altura = %.2f\n", altura);
    printf("double pi     = %.15f\n", pi);
    printf("char   letra  = %c (codigo ASCII %d)\n", letra, letra);

    /* Truncamento: ao guardar um real em int, a parte decimal e descartada */
    truncado = 9.99;
    printf("\nint truncado = 9.99  -> %d\n", truncado);
    truncado = -9.99;
    printf("int truncado = -9.99 -> %d\n", truncado);

    /* Divisao inteira x divisao real */
    printf("\n7 / 2         = %d\n", 7 / 2);
    printf("7 %% 2         = %d\n", 7 % 2);
    printf("7.0 / 2       = %.2f\n", 7.0 / 2);
    printf("(float) 7 / 2 = %.2f\n", (float) 7 / 2);
    printf("(float)(7 / 2)= %.2f\n", (float)(7 / 2));

    /* Guardar em float NAO resolve: a divisao ja foi inteira */
    resultado = 7 / 2;
    printf("float resultado = 7 / 2 -> %.1f\n", resultado);
    return 0;
}
