/* imc.c - Calcula o Indice de Massa Corporal
 * Aluno: Yuri Navas Moreira - RGM 471063131 */
#include <stdio.h>

int main(void) {
    float peso, altura, imc;

    printf("Peso (kg): ");
    scanf("%f", &peso);
    printf("Altura (m): ");
    scanf("%f", &altura);

    imc = peso / (altura * altura);   /* parenteses garantem altura ao quadrado */

    printf("IMC = %.2f\n", imc);
    if (imc < 18.5)      printf("Abaixo do peso\n");
    else if (imc < 25)   printf("Peso normal\n");
    else if (imc < 30)   printf("Sobrepeso\n");
    else                 printf("Obesidade\n");
    return 0;
}
