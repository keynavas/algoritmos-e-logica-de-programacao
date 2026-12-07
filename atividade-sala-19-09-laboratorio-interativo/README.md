# Relatório do Laboratório Interativo – Aulas 06 e 07
**Atividade em Sala – 19/09**

| Aluno | RGM |
|-------|-----|
| Yuri Navas Moreira | 471063131 |

Os programas citados estão na pasta [`programas/`](programas/). Todas as saídas mostradas aqui foram copiadas de execuções reais.

```bash
gcc -Wall -o tipos programas/tipos.c && ./tipos
```

---

## 1. Tipos de dados e variáveis

Variável é um espaço na memória com nome e tipo. O tipo define **que valores cabem ali** e **quanto de memória é usado**. No laboratório usamos quatro tipos:

| Tipo | O que guarda | Tamanho comum | Formato no printf/scanf | Exemplo |
|------|--------------|---------------|--------------------------|---------|
| `int` | Números inteiros | 4 bytes | `%d` | `int idade = 20;` |
| `float` | Números reais, ~7 dígitos de precisão | 4 bytes | `%f` | `float altura = 1.75f;` |
| `double` | Números reais, ~15 dígitos de precisão | 8 bytes | `%f` no printf, `%lf` no scanf | `double pi = 3.141592653589793;` |
| `char` | Um caractere, guardado como código numérico (ASCII) | 1 byte | `%c` | `char letra = 'A';` |

**Declarar** é criar a variável (`int idade;`). **Atribuir** é colocar um valor nela (`idade = 20;`). Dá para fazer os dois juntos: `int idade = 20;`.

### Truncamento: decimal guardado em `int`
Quando um número com vírgula é guardado num `int`, o C **descarta a parte decimal**. Ele não arredonda.

```c
int truncado = 9.99;   // fica 9, e não 10
truncado = -9.99;      // fica -9 (corta em direção ao zero)
```
Saída real de `tipos.c`:
```
int truncado = 9.99  -> 9
int truncado = -9.99 -> -9
char   letra  = A (codigo ASCII 65)
```
A última linha mostra que um `char` é um número por baixo: `'A'` é 65.

---

## 2. Entrada e saída (scanf / printf)

- `printf` **mostra** dados na tela. O texto entre aspas leva **especificadores de formato** que são trocados pelos valores.
- `scanf` **lê** do teclado e guarda na variável. Ele precisa do **endereço** da variável, por isso usa `&` (`scanf("%f", &peso);`).

| Especificador | Uso |
|---------------|-----|
| `%d` | `int` |
| `%f` | `float` (e `double` no printf) |
| `%.2f` | Real com **2 casas decimais** |
| `%c` | `char` |
| `%%` | Mostra o próprio símbolo `%` |
| `\n` | Pula linha |

### Programas de exemplo

**IMC** (`imc.c`): lê peso e altura como `float` e calcula `peso / (altura * altura)`.
```
Peso (kg): 70
Altura (m): 1.75
IMC = 22.86
Peso normal
```
Sem o `%.2f`, o resultado sairia `22.857143`. O formato deixa a resposta mais fácil de ler.

**Celsius → Fahrenheit** (`celsius_fahrenheit.c`): `F = C × 9 / 5 + 32`.
```
Temperatura em Celsius: 25
25.0 C = 77.0 F
Versao errada com 9/5 inteiro: 57.0 F
```
A linha "errada" foi de propósito, e ela é explicada na seção 3.

**Média** (`media.c`): lê três notas com um só `scanf("%f %f %f", &n1, &n2, &n3)`.
```
Digite as tres notas: 7 5.5 8
Media = 6.83
Situacao: Aprovado
Media SEM parenteses (errada): 15.17
```

**Par ou ímpar** (`par_impar.c`): lê um `int` com `%d` e usa o operador `%`.
```
Digite um numero inteiro: 7          Digite um numero inteiro: 10
7 % 2 = 1                            10 % 2 = 0
7 e IMPAR                            10 e PAR
```

---

## 3. Operadores aritméticos, divisão inteira × real e módulo

| Operador | Significado | Exemplo | Resultado |
|----------|-------------|---------|-----------|
| `+` `-` | Soma, subtração | `7 - 2` | 5 |
| `*` | Multiplicação | `7 * 2` | 14 |
| `/` | Divisão | `7 / 2` | **3** (se os dois forem `int`) |
| `%` | Resto da divisão (só com inteiros) | `7 % 2` | 1 |

### Divisão inteira × divisão real
A regra é: **se os dois lados da divisão são inteiros, o resultado é inteiro** e a parte decimal some. Basta um dos lados ser real para a divisão ser real.

Saída real de `tipos.c`:
```
7 / 2         = 3
7 % 2         = 1
7.0 / 2       = 3.50
(float) 7 / 2 = 3.50
(float)(7 / 2)= 3.00
```

**Casting** é converter um valor para outro tipo, escrevendo o tipo entre parênteses. A posição dele importa:
- `(float) 7 / 2`: o 7 vira 7.0 **antes** de dividir, então o resultado é 3.5.
- `(float)(7 / 2)`: a divisão inteira acontece **primeiro** e dá 3, e só depois vira 3.0. O casting chegou tarde.

O mesmo erro apareceu no programa de temperatura: em `celsius * (9 / 5) + 32`, o `9 / 5` vale **1**, então 25 °C virou 57 °F em vez de 77 °F. Na versão certa, `celsius * 9 / 5`, a conta começa por `celsius * 9`, que é `float`, e a divisão já é real.

### Módulo para par ou ímpar
`n % 2` é o resto da divisão por 2: dá **0 para pares** e **1 para ímpares**. Por isso o teste `if (numero % 2 == 0)` funciona.

---

## 4. Precedência, operadores relacionais e lógicos

### Ordem de precedência (da maior para a menor)
| Nível | Operadores |
|-------|-----------|
| 1 | `( )` parênteses |
| 2 | `!` (não), casting `(tipo)` |
| 3 | `*` `/` `%` |
| 4 | `+` `-` |
| 5 | `>` `<` `>=` `<=` |
| 6 | `==` `!=` |
| 7 | `&&` (e) |
| 8 | `\|\|` (ou) |

Operadores do mesmo nível são feitos **da esquerda para a direita**: `10 - 4 - 3 = 3` e `10 / 3 * 3 = 9` (primeiro `10 / 3 = 3`, depois `3 * 3`).

Saída real de `precedencia.c`:
```
2 + 3 * 4        = 14
(2 + 3) * 4      = 20
10 - 4 - 3       = 3
10 / 3 * 3       = 9
```
A média sem parênteses também mostra isso: `n1 + n2 + n3 / 3` divide **só o n3** e deu 15.17 em vez de 6.83.

### Relacionais e lógicos
Em C não existe um tipo "verdadeiro/falso" nesses exemplos: uma comparação **devolve 1 se for verdadeira e 0 se for falsa**.

| Relacional | Significado | | Lógico | Significado |
|-----------|-------------|---|--------|-------------|
| `==` | igual | | `&&` | E: 1 só se os dois forem 1 |
| `!=` | diferente | | `\|\|` | OU: 1 se pelo menos um for 1 |
| `>` `<` `>=` `<=` | maior, menor… | | `!` | NÃO: inverte 1 ↔ 0 |

Com `a = 5`, `b = 3` e `c = 2`:
```
a > b  = 1        (a > b) && (b > c) = 1
a == b = 0        (a < b) || (b > c) = 1
a != b = 1        !(a > b)           = 0
```

### Rastreamento passo a passo
Expressão: **`a + b * c > 10 && !(a == b) || c % 2`**, com `a = 5`, `b = 3`, `c = 2`.

| Passo | O que é resolvido | Por quê | Expressão depois do passo |
|-------|-------------------|---------|---------------------------|
| 1 | `(a == b)` → `(5 == 3)` = **0** | Parênteses primeiro | `a + b * c > 10 && !0 \|\| c % 2` |
| 2 | `!0` = **1** | `!` vem antes da aritmética | `a + b * c > 10 && 1 \|\| c % 2` |
| 3 | `b * c` = 3 × 2 = **6** | `*` e `%`, da esquerda para a direita | `a + 6 > 10 && 1 \|\| c % 2` |
| 4 | `c % 2` = 2 % 2 = **0** | Mesmo nível do `*` | `a + 6 > 10 && 1 \|\| 0` |
| 5 | `a + 6` = **11** | `+` depois de `*` | `11 > 10 && 1 \|\| 0` |
| 6 | `11 > 10` = **1** | Relacional depois da aritmética | `1 && 1 \|\| 0` |
| 7 | `1 && 1` = **1** | `&&` antes de `\|\|` | `1 \|\| 0` |
| 8 | `1 \|\| 0` = **1** | Último operador | **1** |

O programa confirmou o resultado: `a + b * c > 10 && !(a == b) || c % 2 = 1`.

Ao compilar essa linha, o `gcc -Wall` mostrou o aviso *"suggest parentheses around '&&' within '||'"*. O resultado estava certo, mas o compilador recomenda parênteses porque misturar `&&` e `||` confunde quem lê. No código final escrevi `((a + b * c > 10) && !(a == b)) || (c % 2)`, que dá o mesmo valor e é mais claro.

---

## 5. Conclusão: o que eu aprendi

O ponto mais importante do laboratório foi perceber que **o tipo das variáveis muda o resultado das contas**, e não só a forma de mostrar o valor. A mesma conta de 25 °C deu 77 °F ou 57 °F dependendo de onde ficou a divisão inteira, e o compilador não acusou nenhum erro, porque para ele as duas versões são válidas. Então não basta o programa compilar: é preciso testar com valores conhecidos e conferir a resposta.

O segundo ponto foi a precedência. Na média, a falta de um par de parênteses deu 15.17 em vez de 6.83. Na expressão lógica, o rastreamento passo a passo mostrou que o C segue uma ordem fixa, que nem sempre é a ordem em que a gente lê. Usar parênteses, mesmo quando não são obrigatórios, deixa o código mais seguro e mais fácil de entender, e foi exatamente isso que o aviso do `gcc` sugeriu.

Também ficou claro para que serve cada detalhe do `printf` e do `scanf`: o `%.2f` deixa a saída legível, o `&` no `scanf` indica onde guardar o valor, e o `%` como operador (resto) é uma ferramenta simples que resolve problemas como par ou ímpar.
