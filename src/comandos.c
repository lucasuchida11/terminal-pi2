/* Comandos basicos: ajuda, ec, criar e cat */
#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "comandos.h"

/* Ajuda dos comandos: cada linha tem nome, descricao, uso e exemplo */
char *ajuda[][4] = {
    {"ajuda", "mostra os comandos", "ajuda [comando]", "ajuda cesar"},
    {"sair", "fecha o terminal", "sair", "sair"},
    {"ec", "repete um texto", "ec <texto>", "ec ola mundo"},
    {"criar", "cria um arquivo com um texto", "criar <arquivo> <texto>", "criar msg.txt def"},
    {"cat", "mostra o conteudo de um arquivo", "cat <arquivo>", "cat msg.txt"},
    {"cesar", "cifra ou decifra com a cifra de Cesar (chave 0 a 25)",
     "cesar cifrar|decifrar -t <texto> <chave>  ou  -f <arquivo> <chave>",
     "cesar cifrar -t ABC 3  ->  DEF"},
    {"afim", "cifra ou decifra com a cifra afim (chave a b)",
     "afim cifrar|decifrar -t <texto> <a> <b>  ou  -f <arquivo> <a> <b>\n"
     "     a: 1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23 ou 25   b: 0 a 25",
     "afim cifrar -t ABC 5 8  ->  INS"},
    {"registrar", "cria uma conta", "registrar <usuario>", "registrar ana"},
    {"login", "entra em uma conta", "login <usuario>", "login ana"},
    {"logout", "sai da conta", "logout", "logout"},
    {"quem-sou", "mostra quem esta logado", "quem-sou", "quem-sou"},
};
int total_comandos = 11;

void cmd_ajuda(char linha[])
{
    char nome[50] = "";
    int i;
    sscanf(linha, "%*s %49s", nome);   /* %*s pula a palavra "ajuda" */

    if (strcmp(nome, "") == 0) {
        printf("Comandos disponiveis:\n");
        for (i = 0; i < total_comandos; i++)
            printf("  %-10s %s\n", ajuda[i][0], ajuda[i][1]);
        return;
    }
    for (i = 0; i < total_comandos; i++) {
        if (strcmp(nome, ajuda[i][0]) == 0) {
            printf("%s: %s\n", ajuda[i][0], ajuda[i][1]);
            printf("Uso: %s\n", ajuda[i][2]);
            printf("Exemplo: %s\n", ajuda[i][3]);
            return;
        }
    }
    printf("comando desconhecido: %s\n", nome);
}

void cmd_ec(char linha[])
{
    char *texto = depois_das_palavras(linha, 1);
    if (strcmp(texto, "") == 0) {
        printf("erro: falta o texto. Uso: ec <texto>\n");
        return;
    }
    if (!tirar_aspas(texto)) {
        printf("erro: aspas sem fechar\n");
        return;
    }
    printf("%s\n", texto);
}

void cmd_criar(char linha[])
{
    char nome[100] = "";
    char *texto;
    FILE *arquivo;

    sscanf(linha, "%*s %99s", nome);
    texto = depois_das_palavras(linha, 2);

    if (strcmp(nome, "") == 0 || strchr(nome, '/') != NULL || strchr(nome, '\\') != NULL) {
        printf("erro: nome de arquivo vazio ou invalido (nao use barras)\n");
        return;
    }
    if (strcmp(texto, "") == 0) {
        printf("erro: falta o texto. Uso: criar <arquivo> <texto>\n");
        return;
    }
    if (!tirar_aspas(texto)) {
        printf("erro: aspas sem fechar\n");
        return;
    }

    arquivo = fopen(nome, "w");   /* "w" cria o arquivo ou apaga o que tinha */
    if (arquivo == NULL) {
        printf("erro: nao foi possivel criar o arquivo\n");
        return;
    }
    fprintf(arquivo, "%s\n", texto);
    fclose(arquivo);
    printf("arquivo %s criado\n", nome);
}

void cmd_cat(char linha[])
{
    char nome[100] = "";
    FILE *arquivo;
    int c;

    sscanf(linha, "%*s %99s", nome);
    if (strcmp(nome, "") == 0) {
        printf("erro: falta o nome do arquivo. Uso: cat <arquivo>\n");
        return;
    }
    arquivo = fopen(nome, "r");
    if (arquivo == NULL) {
        printf("arquivo nao encontrado\n");
        return;
    }
    while ((c = fgetc(arquivo)) != EOF)   /* le letra por letra ate o fim */
        putchar(c);
    fclose(arquivo);
}
