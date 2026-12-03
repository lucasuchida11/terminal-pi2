/* Funcoes para tratar a linha digitada */
#include <stdio.h>
#include <string.h>
#include "parser.h"

/* Le uma linha do teclado e tira o Enter.
   Devolve 1 se deu certo, 0 se a entrada acabou e -1 se a linha
   nao coube no texto (nesse caso o resto da linha e jogado fora). */
int ler_linha(char texto[], int tam)
{
    int c;
    if (fgets(texto, tam, stdin) == NULL)
        return 0;
    if (strchr(texto, '\n') == NULL && !feof(stdin)) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;   /* joga fora o que sobrou da linha */
        return -1;
    }
    tirar_enter(texto);
    return 1;
}

/* Tira o Enter (\n) e os espacos que sobraram no final do texto */
void tirar_enter(char texto[])
{
    int n = strlen(texto);
    while (n > 0 && (texto[n - 1] == '\n' || texto[n - 1] == '\r' || texto[n - 1] == ' ')) {
        texto[n - 1] = '\0';
        n--;
    }
}

/* Se o texto estiver entre aspas, tira as aspas.
   Devolve 0 se o texto comeca com aspas mas nao fecha (ex.: "ola). */
int tirar_aspas(char texto[])
{
    int i, n = strlen(texto);
    if (n == 0 || texto[0] != '"')
        return 1;               /* nao tem aspas, nao muda nada */
    if (n < 2 || texto[n - 1] != '"')
        return 0;               /* abriu aspas e nao fechou */
    for (i = 0; i < n - 2; i++)
        texto[i] = texto[i + 1];
    texto[n - 2] = '\0';
    return 1;
}

/* Devolve o que vem depois das primeiras n palavras da linha.
   Ex.: depois_das_palavras("criar a.txt ola mundo", 2) -> "ola mundo" */
char *depois_das_palavras(char linha[], int n)
{
    int i = 0;
    while (n > 0) {
        while (linha[i] == ' ')
            i++;                                   /* pula os espacos */
        while (linha[i] != ' ' && linha[i] != '\0')
            i++;                                   /* pula a palavra */
        n--;
    }
    while (linha[i] == ' ')
        i++;
    return &linha[i];
}

/* Corta a ultima palavra do texto e devolve ela.
   Ex.: "ABC 5 8" vira "ABC 5" e a funcao devolve "8".
   Devolve NULL se o texto tiver uma palavra so. */
char *separar_ultima_palavra(char texto[])
{
    char *espaco = strrchr(texto, ' ');
    if (espaco == NULL)
        return NULL;
    *espaco = '\0';       /* corta o texto no ultimo espaco */
    tirar_enter(texto);   /* tira espacos que sobraram antes do corte */
    return espaco + 1;
}

/* Transforma um texto como "25" no numero 25.
   Aceita so digitos, no maximo 3. Devolve -1 se nao for um numero. */
int texto_para_numero(char texto[])
{
    int i, numero = 0;
    if (strlen(texto) == 0 || strlen(texto) > 3)
        return -1;
    for (i = 0; texto[i] != '\0'; i++) {
        if (texto[i] < '0' || texto[i] > '9')
            return -1;
        numero = numero * 10 + (texto[i] - '0');
    }
    return numero;
}
