# Atividade 3 – Caixa Eletrônico (ATM) – Parte 2

## Integrantes do grupo
| Nome | RA |
|------|----|
| Nome Completo 1 | 000000 |
| Nome Completo 2 | 000000 |
| Nome Completo 3 | 000000 |

Repositório: https://github.com/keynavas/algoritmos-e-logica-de-programacao/tree/main/atividade-03-caixa-eletronico-parte-2

---

## Como compilar e executar
```bash
gcc -Wall -o caixa2 caixa2.c
./caixa2
```
Na primeira execução, o programa cria três arquivos de dados na mesma pasta:

| Arquivo | Conteúdo | Valor inicial |
|---------|----------|---------------|
| `conta.txt` | Saldo da conta do cliente | R$ 1.000 |
| `notas.txt` | Quantidade de cada nota no caixa (`nota quantidade`) | 10 de cada |
| `historico.txt` | Um saque por linha: nº, valor, notas entregues, data | vazio |

Os dados ficam salvos entre uma execução e outra. Para recomeçar do zero, apague os três arquivos.

---

## O que mudou em relação à Atividade 1
| Recurso | Como foi feito |
|---------|----------------|
| Menu em laço | `do { ... } while (opcao != 0)` com `switch/case`. Opção inválida (número ou letra) mostra um aviso e volta ao menu |
| Saldo × estoque | O **saldo da conta** (`conta.txt`) é separado do **estoque de notas** do caixa (`notas.txt`). O saque precisa caber nos dois |
| Funções e ponteiros | Cada tarefa fica numa função com protótipo. `realizar_saque` recebe `int *saldo` e `int *total_saques` e altera as variáveis do `main` por referência |
| Histórico | `struct Saque` (número, valor, notas, data) em um vetor, gravado e lido de `historico.txt`, com teste de falha na abertura |
| Ordenação | Bubble Sort sobre uma **cópia** do histórico, do maior para o menor valor. O arquivo mantém a ordem original |
| Recursividade | `distribuir_notas` (escolhe as notas respeitando o estoque) e `total_sacado` (soma do histórico) são recursivas |

### Menu
```
-------------- MENU --------------
  1 - Consultar saldo
  2 - Realizar saque
  3 - Historico de saques
  0 - Sair
```

### Distribuição de notas com estoque limitado
Quando há notas de todos os tipos, a função se comporta como o DIV/MOD da Atividade 1: começa pela nota maior e passa o resto para as menores. Quando falta alguma nota, a recursão volta e tenta com uma nota a menos. Por exemplo, sem notas de R$ 50, um saque de R$ 60 sai como **3 × R$ 20**, enquanto a conta gulosa simples (50 + 10) falharia. Se nenhuma combinação fechar, o saque é recusado e nada é descontado.

---

## Pseudocódigo
```
ALGORITMO CaixaEletronicoParte2

TIPO Saque = REGISTRO
    numero, valor : INTEIRO
    notas[5]      : INTEIRO
    data          : CARACTERE
FIMREGISTRO

CONST VALOR_NOTA[5] = {100, 50, 20, 10, 5}

VAR saldo, total_saques, opcao : INTEIRO
    estoque[5]                 : INTEIRO
    historico[100]             : Saque

INICIO
    carregar_dados(saldo, estoque, historico, total_saques)   // le os 3 arquivos
    REPITA
        ESCREVA menu
        LEIA opcao
        ESCOLHA opcao
            CASO 1: consultar_saldo(saldo, estoque)
            CASO 2: realizar_saque(&saldo, estoque, historico, &total_saques)
            CASO 3: mostrar_historico(historico, total_saques)
            CASO 0: ESCREVA "Obrigado"
            SENAO : ESCREVA "Opcao invalida"
        FIMESCOLHA
    ATE opcao = 0
FIMALGORITMO

PROCEDIMENTO realizar_saque(*saldo, estoque[], historico[], *total_saques)
    LEIA valor
    SE valor <= 0             ENTAO ESCREVA "Erro: maior que zero";     RETORNE
    SE valor MOD 5 <> 0       ENTAO ESCREVA "Erro: multiplo de 5";      RETORNE
    SE valor > *saldo         ENTAO ESCREVA "Erro: saldo insuficiente"; RETORNE
    SE NAO distribuir_notas(valor, 0, estoque, notas)
                              ENTAO ESCREVA "Erro: caixa sem notas";    RETORNE
    PARA i DE 0 ATE 4 FACA
        ESCREVA notas[i], " de ", VALOR_NOTA[i]
        estoque[i] <- estoque[i] - notas[i]
    FIMPARA
    *saldo <- *saldo - valor
    historico[*total_saques] <- novo Saque(valor, notas, data atual)
    *total_saques <- *total_saques + 1
    gravar conta.txt, notas.txt e historico.txt
FIMPROCEDIMENTO

FUNCAO distribuir_notas(valor, i, estoque[], notas[]) : LOGICO   // recursiva
    SE valor = 0 ENTAO zera notas[i..4]; RETORNE VERDADEIRO
    SE i = 5     ENTAO RETORNE FALSO
    qtd <- MINIMO(valor DIV VALOR_NOTA[i], estoque[i])
    ENQUANTO qtd >= 0 FACA
        notas[i] <- qtd
        SE distribuir_notas(valor - qtd * VALOR_NOTA[i], i + 1, estoque, notas)
            ENTAO RETORNE VERDADEIRO
        qtd <- qtd - 1
    FIMENQUANTO
    RETORNE FALSO
FIMFUNCAO

PROCEDIMENTO mostrar_historico(historico[], n)
    SE n = 0 ENTAO ESCREVA "Nenhum saque"; RETORNE
    copia <- historico
    bubble_sort(copia, n)            // do maior para o menor valor
    PARA i DE 0 ATE n-1 FACA ESCREVA copia[i]
    ESCREVA "Total sacado: ", total_sacado(historico, n)
FIMPROCEDIMENTO

FUNCAO total_sacado(historico[], n) : INTEIRO                     // recursiva
    SE n = 0 ENTAO RETORNE 0
    RETORNE historico[n-1].valor + total_sacado(historico, n-1)
FIMFUNCAO
```

---

## Testes realizados
Os testes foram executados em sequência, numa só sessão, começando do zero (saldo R$ 1.000 e 10 notas de cada).

| # | Opção / entrada | Saldo antes | Esperado | Obtido | Situação |
|---|-----------------|-------------|----------|--------|----------|
| 1 | 1 (saldo) | 1000 | Mostrar saldo e estoque | Saldo R$ 1000 · caixa com R$ 1850 em notas | ✅ |
| 2 | Saque **50** | 1000 | 1 × 50 | 1 × 50 · novo saldo 950 | ✅ Válido |
| 3 | Saque **95** | 950 | 1 × 50, 2 × 20, 1 × 5 | Igual · novo saldo 855 | ✅ Válido |
| 4 | Saque **123** | 855 | Erro: múltiplo de 5 | "Erro: o valor deve ser multiplo de 5" | ✅ Recusado |
| 5 | Saque **1005** | 855 | Erro: saldo insuficiente | "Erro: saldo insuficiente. Seu saldo e R$ 855." | ✅ Recusado |
| 6 | Saque **285** | 855 | 2 × 100, 1 × 50, 1 × 20, 1 × 10, 1 × 5 | Igual · novo saldo 570 | ✅ Válido |
| 7 | Saque 0 e -10 | 570 | Erro: maior que zero | "Erro: o valor do saque deve ser maior que zero." | ✅ Recusado |
| 8 | Saque `abc` | 570 | Erro de digitação | "Erro: digite apenas numeros inteiros." | ✅ Recusado |
| 9 | Opções 9 e `x` | – | Opção inválida | "Opcao invalida. Escolha 0, 1, 2 ou 3." e volta ao menu | ✅ |
| 10 | 3 (histórico) | – | 285, 95, 50 nessa ordem; total 430 | Igual (saída abaixo) | ✅ |
| 11 | Fechar e abrir de novo, opção 1 | – | Saldo mantido em 570 | Saldo R$ 570 · 7 notas de 50 | ✅ Persistiu |
| 12 | Estoque sem 50 e sem 10, saque **60** | – | 3 × 20 | 3 × 20 | ✅ Válido |
| 13 | Mesmo estoque, saque **70** | – | Erro: caixa sem notas | "Erro: o caixa nao tem notas suficientes para R$ 70." | ✅ Recusado |

### Saída real do histórico (teste 10)
```
HISTORICO DE SAQUES (do maior para o menor valor)
  N.  | Data             | Valor   | Notas
------+------------------+---------+---------------------------
    3 | 06/12/2026 22:02 | R$  285 | 2x100 1x50 1x20 1x10 1x5
    2 | 06/12/2026 22:02 | R$   95 | 1x50 2x20 1x5
    1 | 06/12/2026 22:02 | R$   50 | 1x50

Quantidade de saques: 3
Total sacado: R$ 430
```

### Arquivos gravados depois dos testes 1 a 10
```
conta.txt          notas.txt        historico.txt
570                100 8            1 50 0 1 0 0 0 06/12/2026 22:02
                   50 7             2 95 0 1 2 0 1 06/12/2026 22:02
                   20 7             3 285 2 1 1 1 1 06/12/2026 22:02
                   10 9
                   5 8
```
