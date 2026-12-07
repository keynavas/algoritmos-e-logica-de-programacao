# Atividade 1 – Caixa Eletrônico (ATM Simplificado)

## Integrantes do grupo
| Nome | RA |
|------|----|
| Nome Completo 1 | 000000 |
| Nome Completo 2 | 000000 |
| Nome Completo 3 | 000000 |

Repositório: https://github.com/keynavas/algoritmos-e-logica-de-programacao/tree/main/atividade-01-caixa-eletronico

---

## Como compilar e executar
```bash
gcc -Wall -o caixa caixa.c
./caixa
```
O programa começa com **saldo de R$ 1.000**, aceita vários saques seguidos e atualiza o saldo depois de cada um.

---

## Passo 1 – Pseudocódigo
```
ALGORITMO CaixaEletronico
VAR
    saldo, saque, resto            : INTEIRO
    n100, n50, n20, n10, n5        : INTEIRO
    continuar                      : CARACTERE
INICIO
    saldo <- 1000
    continuar <- 'S'

    ENQUANTO continuar = 'S' FACA
        ESCREVA "Saldo atual: ", saldo
        ESCREVA "Digite o valor do saque: "
        LEIA saque

        SE saque <= 0 ENTAO
            ESCREVA "Erro: o valor deve ser maior que zero"
        SENAO SE saque MOD 5 <> 0 ENTAO
            ESCREVA "Erro: o valor deve ser multiplo de 5"
        SENAO SE saque > saldo ENTAO
            ESCREVA "Erro: saldo insuficiente"
        SENAO
            resto <- saque
            n100  <- resto DIV 100     resto <- resto MOD 100
            n50   <- resto DIV 50      resto <- resto MOD 50
            n20   <- resto DIV 20      resto <- resto MOD 20
            n10   <- resto DIV 10      resto <- resto MOD 10
            n5    <- resto DIV 5

            ESCREVA "Notas entregues:"
            ESCREVA n100, " de 100; ", n50, " de 50; ", n20, " de 20; ",
                    n10, " de 10; ", n5, " de 5"

            saldo <- saldo - saque
            ESCREVA "Novo saldo: ", saldo
        FIMSE

        ESCREVA "Deseja fazer outro saque? (S/N)"
        LEIA continuar
    FIMENQUANTO

    ESCREVA "Obrigado por usar o caixa eletronico!"
FIMALGORITMO
```

---

## Passo 2 – Variáveis
| Variável | Tipo | Para que serve |
|----------|------|----------------|
| `saldo` | `int` | Dinheiro disponível na conta (começa em R$ 1.000) |
| `saque` | `int` | Valor que o usuário quer sacar |
| `resto` | `int` | Quanto ainda falta distribuir em notas durante o cálculo |
| `n100`, `n50`, `n20`, `n10`, `n5` | `int` | Quantidade de cada nota entregue |
| `continuar` | `char` | Resposta S/N que controla a repetição |

Todos os valores são inteiros porque o caixa só trabalha com notas, sem centavos.

---

## Passo 3 – Validações (estruturas condicionais)
As verificações acontecem nesta ordem, e cada erro tem uma mensagem própria:

1. **Valor positivo:** `saque <= 0` → "o valor do saque deve ser maior que zero".
2. **Múltiplo de 5:** `saque % 5 != 0` → "o valor deve ser múltiplo de 5". A menor nota é R$ 5, então valores como 123 não podem ser pagos.
3. **Saldo suficiente:** `saque > saldo` → "saldo insuficiente", mostrando o saldo atual.

O cálculo das notas só roda quando o saque passa pelas três verificações.

---

## Passo 4 – Cálculo das notas (DIV e MOD)
A estratégia é a "gulosa": começa pela nota maior e passa o que sobra para a próxima.

Exemplo com **R$ 285**:
| Nota | Conta | Quantidade | Sobra |
|------|-------|-----------|-------|
| 100 | 285 / 100 | **2** | 285 % 100 = 85 |
| 50 | 85 / 50 | **1** | 85 % 50 = 35 |
| 20 | 35 / 20 | **1** | 35 % 20 = 15 |
| 10 | 15 / 10 | **1** | 15 % 10 = 5 |
| 5 | 5 / 5 | **1** | 0 |

Resultado: 2 × 100 + 1 × 50 + 1 × 20 + 1 × 10 + 1 × 5 = 285 ✔

---

## Passo 5 – Testes realizados

Os testes foram executados em sequência, na mesma sessão, começando com saldo de R$ 1.000.

| # | Entrada | Saldo antes | Resultado esperado | Resultado obtido | Situação |
|---|---------|-------------|--------------------|------------------|----------|
| 1 | 50 | 1000 | 1 × R$ 50 | 1 × R$ 50 · novo saldo 950 | ✅ Válido |
| 2 | 95 | 950 | 1 × 50, 2 × 20, 1 × 5 | 1 × 50, 2 × 20, 1 × 5 · novo saldo 855 | ✅ Válido |
| 3 | 123 | 855 | Erro: não é múltiplo de 5 | "Erro: o valor deve ser multiplo de 5" | ✅ Recusado |
| 4 | 1005 | 855 | Erro: saldo insuficiente | "Erro: saldo insuficiente. Seu saldo e R$ 855." | ✅ Recusado |
| 5 | 285 | 855 | 2 × 100, 1 × 50, 1 × 20, 1 × 10, 1 × 5 | Igual ao esperado · novo saldo 570 | ✅ Válido |
| 6 | 0 | 570 | Erro: valor deve ser maior que zero | "Erro: o valor do saque deve ser maior que zero." | ✅ Recusado |
| 7 | -10 | 570 | Erro: valor deve ser maior que zero | "Erro: o valor do saque deve ser maior que zero." | ✅ Recusado |

O teste 4 (1005) também foi feito com saldo cheio de R$ 1.000 e foi recusado do mesmo jeito: 1005 é múltiplo de 5, mas passa do saldo.

### Saída real do programa (testes 1 a 4)
```
Saldo atual: R$ 1000
Digite o valor do saque: R$ 50

Saque de R$ 50 autorizado. Notas entregues:
  1 nota(s) de R$ 50
Novo saldo: R$ 950

Saldo atual: R$ 950
Digite o valor do saque: R$ 95

Saque de R$ 95 autorizado. Notas entregues:
  1 nota(s) de R$ 50
  2 nota(s) de R$ 20
  1 nota(s) de R$ 5
Novo saldo: R$ 855

Saldo atual: R$ 855
Digite o valor do saque: R$ 123
Erro: o valor deve ser multiplo de 5 (menor nota e R$ 5).

Saldo atual: R$ 855
Digite o valor do saque: R$ 1005
Erro: saldo insuficiente. Seu saldo e R$ 855.
```
