/*
 * ======================================================================
 *  ATIVIDADE 2 - CRIPTOGRAFIA SIMPLES
 *               (CIFRA DE CESAR + SEQUENCIA NUMERICA)
 * ======================================================================
 *  Aluno : Yuri Navas Moreira - RGM 471063131
 *  GitHub: https://github.com/keynavas/algoritmos-e-logica-de-programacao/tree/main/atividade-02-cifra-cesar-sequencia
 *
 *  Compilar: gcc -Wall -o cifra atividade2_cifra_cesar_sequencia.c
 *  Executar: ./cifra        (no Windows: cifra.exe)
 *
 * ----------------------------------------------------------------------
 *  COMO USAR
 * ----------------------------------------------------------------------
 *  Menu: 1 Cifrar | 2 Decifrar | 3 Comparar sequencias | 4 Forca bruta
 *        0 Sair
 *  - Palavra: 1 a 15 letras A-Z, sem acentos/numeros/simbolos
 *    (convertida para maiusculas; entrada invalida e pedida de novo).
 *  - SHIFT: inteiro de 0 a 25.
 *  - Sequencia: menu 1 PA | 2 PG | 3 Fibonacci | 4 Primos
 *    (PA e PG pedem tambem o primeiro termo a1 e a razao).
 *
 * ----------------------------------------------------------------------
 *  LOGICA DAS DUAS CAMADAS
 * ----------------------------------------------------------------------
 *  Camada 1 (Cesar, deslocamento fixo):  c1[i] = (p[i] + SHIFT) mod 26
 *  Camada 2 (sequencia, por posicao):    c[i]  = (c1[i] + seq[i]) mod 26
 *  => cada letra anda SHIFT + seq[i] casas; o mod 26 "da a volta"
 *     no alfabeto (Z + 1 = A). Decifrar faz o caminho inverso
 *     (subtrai seq[i], depois SHIFT); mod26() trata negativos.
 *
 *  PA: a1, a1+r, a1+2r...   PG: a1, a1*q, a1*q^2... (mod 26, sem overflow)
 *  Fibonacci: 1,1,2,3,5,8...   Primos: 2,3,5,7,11...
 *
 * ----------------------------------------------------------------------
 *  EXEMPLOS DE EXECUCAO
 * ----------------------------------------------------------------------
 *  Cifrar CASA, SHIFT=3, Fibonacci:
 *    Pos Letra Seq Desloc Result
 *     0    C    1     4     G
 *     1    A    1     4     E
 *     2    S    2     5     X
 *     3    A    3     6     G         CASA -> GEXG
 *  (As duas letras A viraram E e G: na Cesar pura seriam iguais.)
 *  Decifrar GEXG com os mesmos parametros -> CASA
 *  Cifrar PROGRAMACAO, SHIFT=7, PA(a1=2, r=4) -> YEFBQDTLRTL
 *
 * ----------------------------------------------------------------------
 *  ARQUIVO DE LOG (log_cifra.txt, uma linha por execucao)
 * ----------------------------------------------------------------------
 *  [06/12/2026 21:55:05] OPERACAO=CIFRAR | ENTRADA=CASA | SAIDA=GEXG |
 *  SHIFT=3 | SEQUENCIA=Fibonacci | LETRAS=4
 *  Guarda: data/hora, operacao, palavra, palavra codificada, SHIFT,
 *  tipo de sequencia (com a1 e razao quando houver) e qtd. de letras.
 *
 * ----------------------------------------------------------------------
 *  ANALISE: QUAL SEQUENCIA GERA A CRIPTOGRAFIA MAIS FORTE?
 * ----------------------------------------------------------------------
 *  Mesma palavra (AMOR), SHIFT=5 (opcao 3 do menu):
 *    PA (a1=3, r=5) -> IZGO   chaves: 26 x 26 x 26 = 17.576
 *    PG (a1=3, q=5) -> IGQH   ate 17.576, mas muitas sao fracas
 *    Fibonacci      -> GSVZ   chaves: 26 (so o SHIFT e secreto)
 *    Primos         -> HUYD   chaves: 26 (so o SHIFT e secreto)
 *
 *  1) Fibonacci e Primos sao sequencias publicas e fixas: quem conhece
 *     o algoritmo so precisa testar 26 SHIFTs, igual a Cesar simples.
 *     A opcao 4 demonstra: testa 2 x 26 = 52 combinacoes e filtra as
 *     candidatas com muitas vogais. Elas escondem a frequencia das
 *     letras, mas nao aumentam o numero de chaves.
 *  2) A PA e a mais forte: SHIFT, a1 e r sao secretos (17.576 chaves).
 *     Mesmo assim um computador testa todas em milissegundos.
 *  3) A PG tem pontos fracos: como 26 = 2 x 13, razao par ou multipla
 *     de 13 faz os termos cairem em ciclos curtos ou zerarem
 *     (q=13, a1=2 -> 2, 0, 0, 0...), e ai so sobra a Cesar.
 *     So razoes impares e diferentes de 13 aproveitam a sequencia.
 *  CONCLUSAO: PA > PG (boa razao) > Fibonacci = Primos. Nenhuma e
 *  segura de verdade: o espaco de chaves e minusculo, por isso a
 *  criptografia moderna (ex.: AES) usa chaves de 128 bits ou mais.
 * ======================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LETRAS 15
#define ARQ_LOG    "log_cifra.txt"

/* Tipos de sequência disponíveis no menu */
enum { SEQ_PA = 1, SEQ_PG, SEQ_FIB, SEQ_PRIMOS };

/* ---------- Funções auxiliares ---------- */

/* Módulo 26 que também funciona com números negativos */
int mod26(int x) {
    int r = x % 26;
    return (r < 0) ? r + 26 : r;
}

/* Remove o '\n' deixado pelo fgets */
void tirar_quebra(char *s) {
    s[strcspn(s, "\r\n")] = '\0';
}

/* Lê um inteiro do teclado com validação (repete até ser válido) */
int ler_inteiro(const char *msg, int min, int max) {
    char buf[64];
    char *fim;
    long v;
    while (1) {
        printf("%s", msg);
        if (!fgets(buf, sizeof buf, stdin)) exit(1);
        tirar_quebra(buf);
        v = strtol(buf, &fim, 10);
        if (fim != buf && *fim == '\0' && v >= min && v <= max)
            return (int)v;
        printf("  [!] Valor invalido. Digite um inteiro entre %d e %d.\n", min, max);
    }
}

/*
 * Lê a palavra: até 15 letras, apenas A-Z (sem acentos, números,
 * espaços ou símbolos). Converte tudo para maiúsculas.
 */
void ler_palavra(char *palavra) {
    char buf[128];
    int i, ok;
    while (1) {
        printf("Digite a palavra (ate %d letras, sem acentos): ", MAX_LETRAS);
        if (!fgets(buf, sizeof buf, stdin)) exit(1);
        tirar_quebra(buf);

        ok = (strlen(buf) >= 1 && strlen(buf) <= MAX_LETRAS);
        for (i = 0; ok && buf[i] != '\0'; i++) {
            if (!isalpha((unsigned char)buf[i])) ok = 0;   /* rejeita acento, digito, espaco... */
        }
        if (ok) {
            for (i = 0; buf[i] != '\0'; i++)
                palavra[i] = (char)toupper((unsigned char)buf[i]);
            palavra[i] = '\0';
            return;
        }
        printf("  [!] Use de 1 a %d letras de A a Z, sem acentos ou caracteres especiais.\n", MAX_LETRAS);
    }
}

/* Testa se n é primo */
int eh_primo(int n) {
    int d;
    if (n < 2) return 0;
    for (d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

/* Nome legível de cada sequência (usado na tela e no log) */
const char *nome_sequencia(int tipo) {
    switch (tipo) {
        case SEQ_PA:     return "PA";
        case SEQ_PG:     return "PG";
        case SEQ_FIB:    return "Fibonacci";
        case SEQ_PRIMOS: return "Primos";
        default:         return "?";
    }
}

/*
 * Gera os n primeiros termos da sequência escolhida.
 * Guarda o termo real em 'termos' (para mostrar ao usuário) e
 * já trabalha em mod 26 na PG para evitar overflow.
 * a1 e razao só são usados em PA e PG.
 */
void gerar_sequencia(int tipo, int n, int a1, int razao, long long *termos) {
    int i, cont, candidato;
    long long a, b, t;

    switch (tipo) {
        case SEQ_PA:                        /* a1, a1+r, a1+2r, ... */
            for (i = 0; i < n; i++) termos[i] = a1 + (long long)i * razao;
            break;

        case SEQ_PG:                        /* a1, a1*q, a1*q^2, ... (mod 26) */
            t = a1;
            for (i = 0; i < n; i++) {
                termos[i] = t;
                t = (t * razao) % 26;       /* reduz a cada passo: evita estouro */
            }
            break;

        case SEQ_FIB:                       /* 1, 1, 2, 3, 5, 8, ... */
            a = 1; b = 1;
            for (i = 0; i < n; i++) {
                termos[i] = a;
                t = a + b; a = b; b = t;
            }
            break;

        case SEQ_PRIMOS:                    /* 2, 3, 5, 7, 11, ... */
            cont = 0; candidato = 2;
            while (cont < n) {
                if (eh_primo(candidato)) termos[cont++] = candidato;
                candidato++;
            }
            break;
    }
}

/* ---------- As duas camadas da cifra ---------- */

/* Camada 1: César com volta circular (mod 26). sentido = +1 cifra, -1 decifra */
void camada_cesar(const char *entrada, char *saida, int shift, int sentido) {
    int i;
    for (i = 0; entrada[i] != '\0'; i++)
        saida[i] = (char)('A' + mod26((entrada[i] - 'A') + sentido * shift));
    saida[i] = '\0';
}

/* Camada 2: deslocamento dinâmico por posição usando seq[i] */
void camada_sequencia(const char *entrada, char *saida, const long long *seq, int sentido) {
    int i;
    for (i = 0; entrada[i] != '\0'; i++)
        saida[i] = (char)('A' + mod26((entrada[i] - 'A') + sentido * (int)(seq[i] % 26)));
    saida[i] = '\0';
}

/* Cifrar = César e depois sequência. Decifrar = ordem inversa. */
void cifrar(const char *txt, char *out, int shift, const long long *seq) {
    char meio[MAX_LETRAS + 1];
    camada_cesar(txt, meio, shift, +1);
    camada_sequencia(meio, out, seq, +1);
}

void decifrar(const char *txt, char *out, int shift, const long long *seq) {
    char meio[MAX_LETRAS + 1];
    camada_sequencia(txt, meio, seq, -1);
    camada_cesar(meio, out, shift, -1);
}

/* ---------- Gravação do log ---------- */

void gravar_log(const char *operacao, const char *entrada, const char *saida,
                int shift, int tipo, int a1, int razao, int n) {
    FILE *f = fopen(ARQ_LOG, "a");
    char data[32];
    time_t agora = time(NULL);

    if (!f) {
        printf("  [!] Nao foi possivel abrir %s para gravacao.\n", ARQ_LOG);
        return;
    }
    strftime(data, sizeof data, "%d/%m/%Y %H:%M:%S", localtime(&agora));

    fprintf(f, "[%s] OPERACAO=%s | ENTRADA=%s | SAIDA=%s | SHIFT=%d | SEQUENCIA=%s",
            data, operacao, entrada, saida, shift, nome_sequencia(tipo));
    if (tipo == SEQ_PA || tipo == SEQ_PG)
        fprintf(f, "(a1=%d,%s=%d)", a1, tipo == SEQ_PA ? "r" : "q", razao);
    fprintf(f, " | LETRAS=%d\n", n);
    fclose(f);
    printf("Registro gravado em %s\n", ARQ_LOG);
}

/* ---------- Telas do programa ---------- */

int menu_sequencia(void) {
    printf("\nEscolha a sequencia da Camada 2:\n");
    printf("  1 - Progressao Aritmetica (PA)\n");
    printf("  2 - Progressao Geometrica (PG)\n");
    printf("  3 - Fibonacci\n");
    printf("  4 - Numeros Primos\n");
    return ler_inteiro("Opcao: ", 1, 4);
}

/* Pede a1 e razão somente quando a sequência precisa deles */
void ler_parametros(int tipo, int *a1, int *razao) {
    *a1 = 0; *razao = 0;
    if (tipo == SEQ_PA) {
        *a1    = ler_inteiro("Primeiro termo da PA (a1): ", -1000, 1000);
        *razao = ler_inteiro("Razao da PA (r): ", -1000, 1000);
    } else if (tipo == SEQ_PG) {
        *a1    = ler_inteiro("Primeiro termo da PG (a1): ", 1, 1000);
        *razao = ler_inteiro("Razao da PG (q): ", 1, 1000);
    }
}

void mostrar_tabela(const char *txt, int shift, const long long *seq, const char *res) {
    int i;
    printf("\n Pos | Letra | Seq[i] | Desloc. total (SHIFT+seq) | Resultado\n");
    printf("-----+-------+--------+---------------------------+----------\n");
    for (i = 0; txt[i] != '\0'; i++)
        printf(" %3d |   %c   | %6lld | %25d |    %c\n",
               i, txt[i], seq[i], mod26(shift + (int)(seq[i] % 26)), res[i]);
}

/* Opção 1 e 2 do menu principal: cifrar ou decifrar uma palavra */
void executar(int modo_cifrar) {
    char palavra[MAX_LETRAS + 1], resultado[MAX_LETRAS + 1];
    long long seq[MAX_LETRAS];
    int shift, tipo, a1, razao, n;

    ler_palavra(palavra);
    shift = ler_inteiro("Valor do SHIFT (0 a 25): ", 0, 25);
    tipo  = menu_sequencia();
    ler_parametros(tipo, &a1, &razao);

    n = (int)strlen(palavra);
    gerar_sequencia(tipo, n, a1, razao, seq);

    if (modo_cifrar) cifrar(palavra, resultado, shift, seq);
    else             decifrar(palavra, resultado, shift, seq);

    mostrar_tabela(palavra, shift, seq, resultado);
    printf("\n%s: %s  ->  %s\n", modo_cifrar ? "Cifrada" : "Decifrada", palavra, resultado);
    gravar_log(modo_cifrar ? "CIFRAR" : "DECIFRAR", palavra, resultado,
               shift, tipo, a1, razao, n);
}

/*
 * Opção 3: análise comparativa. Cifra a MESMA palavra com as quatro
 * sequências e mostra quantas chaves um atacante precisaria testar.
 */
void comparar_sequencias(void) {
    char palavra[MAX_LETRAS + 1], resultado[MAX_LETRAS + 1];
    long long seq[MAX_LETRAS];
    int shift, tipo, n;
    int a1 = 3, razao = 5;           /* parâmetros fixos para PA e PG na comparação */

    ler_palavra(palavra);
    shift = ler_inteiro("Valor do SHIFT (0 a 25): ", 0, 25);
    n = (int)strlen(palavra);

    printf("\nComparacao (PA e PG com a1=%d, razao=%d):\n", a1, razao);
    printf("  %-10s %-16s %s\n", "Sequencia", "Resultado", "Chaves possiveis p/ forca bruta");
    for (tipo = SEQ_PA; tipo <= SEQ_PRIMOS; tipo++) {
        gerar_sequencia(tipo, n, a1, razao, seq);
        cifrar(palavra, resultado, shift, seq);
        printf("  %-10s %-16s %s\n", nome_sequencia(tipo), resultado,
               (tipo == SEQ_PA) ? "26 x 26 x 26 = 17.576" :
               (tipo == SEQ_PG) ? "ate 26 x 26 x 26 (muitas fracas)" :
                                  "26 (so o SHIFT e secreto)");
        gravar_log("COMPARAR", palavra, resultado, shift, tipo, a1, razao, n);
    }
    printf("\nConclusao: Fibonacci e Primos nao tem parametro secreto; quebram\n"
           "com as mesmas 26 tentativas de uma Cifra de Cesar simples.\n");
}

/*
 * Opção 4: ataque de força bruta. Testa todos os SHIFT com Fibonacci e
 * Primos e mostra as candidatas com bastante vogal (heurística simples
 * para achar palavras em português).
 */
void forca_bruta(void) {
    char cifrada[MAX_LETRAS + 1], tentativa[MAX_LETRAS + 1];
    long long seq[MAX_LETRAS];
    int tipo, shift, i, n, vogais, achou = 0;

    printf("(Informe uma palavra JA CIFRADA)\n");
    ler_palavra(cifrada);
    n = (int)strlen(cifrada);

    printf("\nCandidatas com >= 35%% de vogais:\n");
    for (tipo = SEQ_FIB; tipo <= SEQ_PRIMOS; tipo++) {
        gerar_sequencia(tipo, n, 0, 0, seq);
        for (shift = 0; shift < 26; shift++) {
            decifrar(cifrada, tentativa, shift, seq);
            vogais = 0;
            for (i = 0; i < n; i++)
                if (strchr("AEIOU", tentativa[i])) vogais++;
            if (vogais * 100 >= 35 * n) {
                printf("  %-10s SHIFT=%2d -> %s\n", nome_sequencia(tipo), shift, tentativa);
                achou = 1;
            }
        }
    }
    if (!achou) printf("  Nenhuma candidata encontrada.\n");
    printf("Total testado: 2 sequencias x 26 SHIFTs = 52 tentativas.\n");
}

int main(void) {
    int opcao;
    printf("=============================================\n");
    printf("   CIFRA EM DUAS CAMADAS (Cesar + Sequencia)\n");
    printf("=============================================\n");

    do {
        printf("\nMENU PRINCIPAL\n");
        printf("  1 - Cifrar palavra\n");
        printf("  2 - Decifrar palavra\n");
        printf("  3 - Comparar sequencias (analise)\n");
        printf("  4 - Ataque de forca bruta (Fibonacci/Primos)\n");
        printf("  0 - Sair\n");
        opcao = ler_inteiro("Opcao: ", 0, 4);

        switch (opcao) {
            case 1: executar(1);           break;
            case 2: executar(0);           break;
            case 3: comparar_sequencias(); break;
            case 4: forca_bruta();         break;
        }
    } while (opcao != 0);

    printf("Encerrado.\n");
    return 0;
}
