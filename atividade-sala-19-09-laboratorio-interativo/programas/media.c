/* media.c - Media de tres notas e situacao do aluno
 * Aluno: Yuri Navas Moreira - RGM 471063131 */
#include <stdio.h>

int main(void) {
    float n1, n2, n3, media;

    printf("Digite as tres notas: ");
    scanf("%f %f %f", &n1, &n2, &n3);

    media = (n1 + n2 + n3) / 3;      /* sem parenteses: n1 + n2 + (n3 / 3) */

    printf("Media = %.2f\n", media);
    if (media >= 6.0) printf("Situacao: Aprovado\n");
    else              printf("Situacao: Reprovado\n");
    printf("Media SEM parenteses (errada): %.2f\n", n1 + n2 + n3 / 3);
    return 0;
}
