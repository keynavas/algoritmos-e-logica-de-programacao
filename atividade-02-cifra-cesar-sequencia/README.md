# Atividade 2 – Criptografia Simples (Cifra de César + Sequência Numérica)

## Integrantes do grupo
| Nome | RA |
|------|----|
| Nome Completo 1 | 000000 |
| Nome Completo 2 | 000000 |
| Nome Completo 3 | 000000 |

Repositório: https://github.com/keynavas/algoritmos-e-logica-de-programacao/tree/main/atividade-02-cifra-cesar-sequencia

---

## Como compilar e executar
```bash
gcc -Wall -o cifra cifra.c
./cifra
```

### Menu principal
| Opção | O que faz |
|-------|-----------|
| 1 | Cifra uma palavra |
| 2 | Decifra uma palavra |
| 3 | Compara as 4 sequências cifrando a mesma palavra (análise) |
| 4 | Ataque de força bruta contra Fibonacci e Primos |
| 0 | Sai |

### Entradas e validação
- **Palavra:** de 1 a 15 letras, só de A a Z. Acentos, números, espaços e símbolos são recusados, e o programa pede a palavra de novo. Letras minúsculas viram maiúsculas.
- **SHIFT:** inteiro de 0 a 25.
- **Sequência:** escolhida em um menu (PA, PG, Fibonacci ou Primos). Para PA e PG, o programa pede também o primeiro termo (a1) e a razão.

---

## Lógica das duas camadas

**Camada 1 – Cifra de César (deslocamento fixo)**
```
c1[i] = (p[i] + SHIFT) mod 26
```
Todas as letras andam o mesmo número de casas. O `mod 26` faz o alfabeto "dar a volta" (Z + 1 = A).

**Camada 2 – Sequência numérica (deslocamento dinâmico por posição)**
```
c[i] = (c1[i] + seq[i]) mod 26
```
Cada posição recebe um deslocamento extra diferente, tirado da sequência. Juntando as duas camadas, a letra da posição `i` anda **SHIFT + seq[i]** casas.

**Decifrar** é fazer o caminho inverso: primeiro subtrai `seq[i]`, depois subtrai `SHIFT`. A função `mod26()` trata números negativos, então a subtração também dá a volta no alfabeto.

| Sequência | Termos | Parâmetros secretos |
|-----------|--------|---------------------|
| PA | a1, a1+r, a1+2r, … | SHIFT, a1, r |
| PG | a1, a1·q, a1·q², … (calculada em mod 26 para não estourar o `int`) | SHIFT, a1, q |
| Fibonacci | 1, 1, 2, 3, 5, 8, … | só o SHIFT |
| Primos | 2, 3, 5, 7, 11, … | só o SHIFT |

---

## Exemplos de execução

**Cifrar "CASA" com SHIFT = 3 e Fibonacci**
```
 Pos | Letra | Seq[i] | Desloc. total (SHIFT+seq) | Resultado
-----+-------+--------+---------------------------+----------
   0 |   C   |      1 |                         4 |    G
   1 |   A   |      1 |                         4 |    E
   2 |   S   |      2 |                         5 |    X
   3 |   A   |      3 |                         6 |    G

Cifrada: CASA  ->  GEXG
```
Repare que as duas letras **A** viraram **E** e **G**. Na César pura, viraram a mesma letra. Esse é o ganho da segunda camada.

**Decifrar "GEXG" com os mesmos parâmetros** → `CASA`

**Cifrar "PROGRAMACAO" com SHIFT = 7 e PA (a1 = 2, r = 4)** → `YEFBQDTLRTL`

---

## Arquivo de log
Toda operação é acrescentada ao arquivo `log_cifra.txt`, uma linha por execução:
```
[06/12/2026 21:55:05] OPERACAO=CIFRAR | ENTRADA=CASA | SAIDA=GEXG | SHIFT=3 | SEQUENCIA=Fibonacci | LETRAS=4
[06/12/2026 21:55:05] OPERACAO=COMPARAR | ENTRADA=AMOR | SAIDA=IZGO | SHIFT=5 | SEQUENCIA=PA(a1=3,r=5) | LETRAS=4
```
Cada linha guarda a data e hora, a operação, a palavra de entrada, a palavra codificada, o SHIFT, o tipo de sequência (com a1 e razão, quando houver) e a quantidade de letras.

---

## Análise: qual sequência dá a criptografia mais forte?

Mesma palavra (`AMOR`), mesmo SHIFT (5), sequências diferentes (opção 3 do menu):

| Sequência | Resultado | Chaves que um atacante precisa testar |
|-----------|-----------|---------------------------------------|
| PA (a1=3, r=5) | IZGO | 26 × 26 × 26 = **17.576** |
| PG (a1=3, q=5) | IGQH | até 17.576, mas muitas combinações são fracas |
| Fibonacci | GSVZ | **26** |
| Primos | HUYD | **26** |

**1. Fibonacci e Primos não acrescentam nenhum segredo.**
As duas sequências são públicas e sempre iguais. Quem conhece o algoritmo só precisa descobrir o SHIFT, ou seja, 26 tentativas, exatamente como na César simples. A opção 4 do programa demonstra isso: testa as 52 combinações (2 sequências × 26 SHIFTs) e filtra as candidatas com bastante vogal. Elas escondem a frequência das letras (letras repetidas viram letras diferentes), mas não aumentam o número de chaves.

**2. A PA é a mais forte das quatro.**
SHIFT, a1 e r são secretos, o que dá 17.576 chaves. Mesmo assim, como tudo é feito em mod 26, `a1` e `r` só importam módulo 26. Um computador testa todas as combinações em milissegundos.

**3. A PG tem pontos fracos escondidos.**
Como 26 = 2 × 13, se a razão `q` for par ou múltiplo de 13, os termos caem em ciclos curtos ou viram 0 (por exemplo, q = 13 e a1 = 2 dão 2, 0, 0, 0, …). A partir daí, a camada 2 deixa de cifrar e sobra só a César. Só razões **ímpares e diferentes de 13** (as que não têm fator comum com 26) aproveitam toda a sequência.

**Conclusão:** a ordem de força é **PA > PG (com boa razão) > Fibonacci = Primos**. Nenhuma delas é segura para uso real: o espaço de chaves é minúsculo e qualquer uma cai por força bruta. O trabalho mostra por que a criptografia moderna (AES, por exemplo) usa chaves de 128 bits ou mais, em vez de deslocamentos de letras.
