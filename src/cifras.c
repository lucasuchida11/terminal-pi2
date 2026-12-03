/* Cifra de Cesar e cifra afim
   Afim:  cifrar   C = (a * P + b) mod 26
          decifrar P = a_inv * (C - b) mod 26
   A cifra de Cesar e a afim com a = 1 (so soma a chave),
   por isso as duas usam as mesmas funcoes. */
#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "cifras.h"

/* Procura o inverso de a, ou seja, o numero i que faz (a * i) % 26 == 1.
   Devolve -1 se nao existir (acontece quando a nao e coprimo de 26). */
int inverso_mod26(int a)
{
    int i;
    for (i = 1; i < 26; i++) {
        if ((a * i) % 26 == 1)
            return i;
    }
    return -1;
}

/* Cifra ou decifra uma letra. Maiuscula continua maiuscula e
   minuscula continua minuscula. O + 26 evita numero negativo. */
char trocar_letra(char c, int a, int b, int decifrar)
{
    char base;
    int x;

    if (c >= 'A' && c <= 'Z')
        base = 'A';
    else if (c >= 'a' && c <= 'z')
        base = 'a';
    else
        return c;   /* espaco, numero e pontuacao nao mudam */

    x = c - base;   /* A = 0, B = 1, ..., Z = 25 */
    if (decifrar)
        x = inverso_mod26(a) * (x - b + 26) % 26;
    else
        x = (a * x + b) % 26;
    return base + x;
}

/* Devolve 0 para "cifrar", 1 para "decifrar" e -1 (com erro) para o resto */
int qual_operacao(char operacao[])
{
    if (strcmp(operacao, "cifrar") == 0)
        return 0;
    if (strcmp(operacao, "decifrar") == 0)
        return 1;
    printf("erro: use cifrar ou decifrar\n");
    return -1;
}

/* Aplica a cifra no texto (-t) ou no arquivo (-f) */
void cifrar_entrada(char modo[], char entrada[], int a, int b, int decifrar)
{
    char nome_saida[TAM + 20];
    FILE *arq_entrada, *arq_saida;
    int i, c;

    if (strcmp(modo, "-t") == 0) {
        if (!tirar_aspas(entrada)) {
            printf("erro: aspas sem fechar\n");
            return;
        }
        for (i = 0; entrada[i] != '\0'; i++)
            printf("%c", trocar_letra(entrada[i], a, b, decifrar));
        printf("\n");
        return;
    }
    if (strcmp(modo, "-f") != 0) {
        printf("erro: use -t para texto ou -f para arquivo\n");
        return;
    }

    arq_entrada = fopen(entrada, "r");
    if (arq_entrada == NULL) {
        printf("arquivo nao encontrado\n");
        return;
    }
    if (decifrar)
        snprintf(nome_saida, sizeof(nome_saida), "%s.decifrado", entrada);
    else
        snprintf(nome_saida, sizeof(nome_saida), "%s.cifrado", entrada);

    arq_saida = fopen(nome_saida, "w");
    if (arq_saida == NULL) {
        printf("erro: nao foi possivel criar %s\n", nome_saida);
        fclose(arq_entrada);
        return;
    }
    while ((c = fgetc(arq_entrada)) != EOF)   /* le letra por letra ate o fim */
        fputc(trocar_letra(c, a, b, decifrar), arq_saida);
    fclose(arq_entrada);
    fclose(arq_saida);
    printf("resultado salvo em %s\n", nome_saida);
}

/* Formato: cesar cifrar|decifrar -t|-f <texto ou arquivo> <chave> */
void cmd_cesar(char linha[])
{
    char operacao[20] = "", modo[5] = "", resto[TAM];
    char *chave;
    int k, decifrar;

    sscanf(linha, "%*s %19s %4s", operacao, modo);
    snprintf(resto, sizeof(resto), "%s", depois_das_palavras(linha, 3));  /* sobra "<texto> <chave>" */

    chave = separar_ultima_palavra(resto);   /* a chave e a ultima palavra */
    if (strcmp(operacao, "") == 0 || strcmp(modo, "") == 0 || chave == NULL) {
        printf("erro: faltam argumentos. Digite: ajuda cesar\n");
        return;
    }
    k = texto_para_numero(chave);
    if (k < 0 || k > 25) {
        printf("erro: a chave precisa ser um numero de 0 a 25\n");
        return;
    }
    decifrar = qual_operacao(operacao);
    if (decifrar == -1)
        return;

    cifrar_entrada(modo, resto, 1, k, decifrar);   /* Cesar = afim com a = 1 e b = k */
}

/* Formato: afim cifrar|decifrar -t|-f <texto ou arquivo> <a> <b> */
void cmd_afim(char linha[])
{
    char operacao[20] = "", modo[5] = "", resto[TAM];
    char *chave_a = NULL, *chave_b;
    int a, b, decifrar;

    sscanf(linha, "%*s %19s %4s", operacao, modo);
    snprintf(resto, sizeof(resto), "%s", depois_das_palavras(linha, 3));  /* sobra "<texto> <a> <b>" */

    /* as duas ultimas palavras sao a chave: primeiro sai o b, depois o a */
    chave_b = separar_ultima_palavra(resto);
    if (chave_b != NULL)
        chave_a = separar_ultima_palavra(resto);
    if (strcmp(operacao, "") == 0 || strcmp(modo, "") == 0 || chave_a == NULL) {
        printf("erro: faltam argumentos. Digite: ajuda afim\n");
        return;
    }
    a = texto_para_numero(chave_a);
    b = texto_para_numero(chave_b);
    if (a < 1 || a > 25 || inverso_mod26(a) == -1) {
        printf("erro: a precisa ser 1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23 ou 25 (coprimo de 26)\n");
        return;
    }
    if (b < 0 || b > 25) {
        printf("erro: b precisa ser um numero de 0 a 25\n");
        return;
    }
    decifrar = qual_operacao(operacao);
    if (decifrar == -1)
        return;

    cifrar_entrada(modo, resto, a, b, decifrar);
}
