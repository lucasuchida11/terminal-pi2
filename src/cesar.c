/* Cifra de Cesar */
#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "cesar.h"

/* Anda k posicoes no alfabeto. O % 26 faz o Z voltar para o A. */
char cesar_letra(char c, int k)
{
    if (c >= 'A' && c <= 'Z')
        return 'A' + (c - 'A' + k) % 26;
    if (c >= 'a' && c <= 'z')
        return 'a' + (c - 'a' + k) % 26;
    return c;   /* espaco, numero e pontuacao nao mudam */
}

/* Formato: cesar cifrar|decifrar -t|-f <texto ou arquivo> <chave> */
void cmd_cesar(char linha[])
{
    char operacao[20] = "", modo[5] = "", resto[TAM];
    char *chave;
    int k, i, c;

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

    if (strcmp(operacao, "decifrar") == 0)
        k = (26 - k) % 26;   /* voltar k posicoes = andar 26 - k */
    else if (strcmp(operacao, "cifrar") != 0) {
        printf("erro: use cifrar ou decifrar\n");
        return;
    }

    if (strcmp(modo, "-t") == 0) {
        if (!tirar_aspas(resto)) {
            printf("erro: aspas sem fechar\n");
            return;
        }
        for (i = 0; resto[i] != '\0'; i++)
            printf("%c", cesar_letra(resto[i], k));
        printf("\n");
    } else if (strcmp(modo, "-f") == 0) {
        char nome_saida[TAM + 20];
        FILE *entrada, *saida;

        entrada = fopen(resto, "r");
        if (entrada == NULL) {
            printf("arquivo nao encontrado\n");
            return;
        }
        if (strcmp(operacao, "cifrar") == 0)
            snprintf(nome_saida, sizeof(nome_saida), "%s.cifrado", resto);
        else
            snprintf(nome_saida, sizeof(nome_saida), "%s.decifrado", resto);

        saida = fopen(nome_saida, "w");
        if (saida == NULL) {
            printf("erro: nao foi possivel criar %s\n", nome_saida);
            fclose(entrada);
            return;
        }
        while ((c = fgetc(entrada)) != EOF)
            fputc(cesar_letra(c, k), saida);
        fclose(entrada);
        fclose(saida);
        printf("resultado salvo em %s\n", nome_saida);
    } else {
        printf("erro: use -t para texto ou -f para arquivo\n");
    }
}
