/* Cifra afim
   Cifrar:   C = (a * P + b) mod 26
   Decifrar: P = a_inv * (C - b) mod 26
   onde a_inv e o inverso de a: (a * a_inv) mod 26 = 1 */
#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "afim.h"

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

/* Cifra uma letra: multiplica por a e soma b */
char afim_cifrar_letra(char c, int a, int b)
{
    if (c >= 'A' && c <= 'Z')
        return 'A' + (a * (c - 'A') + b) % 26;
    if (c >= 'a' && c <= 'z')
        return 'a' + (a * (c - 'a') + b) % 26;
    return c;   /* espaco, numero e pontuacao nao mudam */
}

/* Decifra uma letra: tira b e multiplica pelo inverso de a.
   O + 26 e para a conta nunca ficar negativa. */
char afim_decifrar_letra(char c, int a_inv, int b)
{
    if (c >= 'A' && c <= 'Z')
        return 'A' + (a_inv * (c - 'A' - b + 26)) % 26;
    if (c >= 'a' && c <= 'z')
        return 'a' + (a_inv * (c - 'a' - b + 26)) % 26;
    return c;
}

/* Formato: afim cifrar|decifrar -t|-f <texto ou arquivo> <a> <b> */
void cmd_afim(char linha[])
{
    char operacao[20] = "", modo[5] = "", resto[TAM];
    char *chave_a = NULL, *chave_b;
    int a, b, a_inv, decifrar, i, c;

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
    a_inv = inverso_mod26(a);

    if (strcmp(operacao, "cifrar") == 0)
        decifrar = 0;
    else if (strcmp(operacao, "decifrar") == 0)
        decifrar = 1;
    else {
        printf("erro: use cifrar ou decifrar\n");
        return;
    }

    if (strcmp(modo, "-t") == 0) {
        if (!tirar_aspas(resto)) {
            printf("erro: aspas sem fechar\n");
            return;
        }
        for (i = 0; resto[i] != '\0'; i++) {
            if (decifrar)
                printf("%c", afim_decifrar_letra(resto[i], a_inv, b));
            else
                printf("%c", afim_cifrar_letra(resto[i], a, b));
        }
        printf("\n");
    } else if (strcmp(modo, "-f") == 0) {
        char nome_saida[TAM + 20];
        FILE *entrada, *saida;

        entrada = fopen(resto, "r");
        if (entrada == NULL) {
            printf("arquivo nao encontrado\n");
            return;
        }
        if (decifrar)
            snprintf(nome_saida, sizeof(nome_saida), "%s.decifrado", resto);
        else
            snprintf(nome_saida, sizeof(nome_saida), "%s.cifrado", resto);

        saida = fopen(nome_saida, "w");
        if (saida == NULL) {
            printf("erro: nao foi possivel criar %s\n", nome_saida);
            fclose(entrada);
            return;
        }
        while ((c = fgetc(entrada)) != EOF) {
            if (decifrar)
                fputc(afim_decifrar_letra(c, a_inv, b), saida);
            else
                fputc(afim_cifrar_letra(c, a, b), saida);
        }
        fclose(entrada);
        fclose(saida);
        printf("resultado salvo em %s\n", nome_saida);
    } else {
        printf("erro: use -t para texto ou -f para arquivo\n");
    }
}
