/* Usuarios e sessao: registrar, login, logout e quem-sou */
#include <stdio.h>
#include <string.h>
#include "parser.h"
#include "usuarios.h"

char usuario_logado[50] = "";

/* Transforma a senha em um numero, para nao salvar a senha de verdade.
   Cada letra muda o resultado: h = h * 33 + letra */
unsigned long transformar_senha(char senha[])
{
    unsigned long h = 5381;
    int i;
    for (i = 0; senha[i] != '\0'; i++)
        h = h * 33 + senha[i];
    return h;
}

/* Procura o usuario em usuarios.txt. Se achar, devolve 1 e guarda
   a senha transformada em senha_salva. */
int buscar_usuario(char nome[], unsigned long *senha_salva)
{
    FILE *arquivo = fopen("usuarios.txt", "r");
    char nome_lido[50];
    unsigned long senha_lida;

    if (arquivo == NULL)
        return 0;   /* ainda nao tem ninguem cadastrado */
    while (fscanf(arquivo, "%49s %lu", nome_lido, &senha_lida) == 2) {
        if (strcmp(nome_lido, nome) == 0) {
            *senha_salva = senha_lida;
            fclose(arquivo);
            return 1;
        }
    }
    fclose(arquivo);
    return 0;
}

/* Confere o nome do usuario: nao pode ser vazio, ter espaco
   ou passar de 30 letras. Devolve 1 se estiver tudo certo. */
int nome_valido(char nome[])
{
    if (strcmp(nome, "") == 0 || strchr(nome, ' ') != NULL || strlen(nome) > 30)
        return 0;
    return 1;
}

/* Mostra a mensagem e le a senha. Devolve 0 se deu problema. */
int ler_senha(char mensagem[], char senha[])
{
    int lido;
    printf("%s", mensagem);
    lido = ler_linha(senha, 100);
    if (lido == -1)
        printf("erro: senha muito grande (maximo 98 caracteres)\n");
    return lido == 1;
}

void cmd_registrar(char linha[])
{
    char *nome = depois_das_palavras(linha, 1);
    char senha[100], senha2[100];
    unsigned long lixo;
    FILE *arquivo;

    if (!nome_valido(nome)) {
        printf("erro: nome invalido (uma palavra, ate 30 letras). Uso: registrar <usuario>\n");
        return;
    }
    if (buscar_usuario(nome, &lixo)) {
        printf("erro: o usuario %s ja existe\n", nome);
        return;
    }
    if (!ler_senha("senha: ", senha) || !ler_senha("repita a senha: ", senha2))
        return;
    if (strcmp(senha, senha2) != 0) {
        printf("erro: as senhas sao diferentes\n");
        return;
    }
    if (strcmp(senha, "") == 0) {
        printf("erro: a senha nao pode ser vazia\n");
        return;
    }
    arquivo = fopen("usuarios.txt", "a");   /* "a" escreve no final */
    if (arquivo == NULL) {
        printf("erro: nao foi possivel salvar o usuario\n");
        return;
    }
    fprintf(arquivo, "%s %lu\n", nome, transformar_senha(senha));
    fclose(arquivo);
    printf("usuario %s cadastrado\n", nome);
}

void cmd_login(char linha[])
{
    char *nome = depois_das_palavras(linha, 1);
    char senha[100];
    unsigned long senha_salva;

    if (strcmp(usuario_logado, "") != 0) {
        printf("erro: %s ja esta logado, use logout antes\n", usuario_logado);
        return;
    }
    if (strcmp(nome, "") == 0) {
        printf("erro: falta o usuario. Uso: login <usuario>\n");
        return;
    }
    if (!nome_valido(nome) || !buscar_usuario(nome, &senha_salva)) {
        printf("erro: usuario nao existe\n");
        return;
    }
    if (!ler_senha("senha: ", senha))
        return;
    if (transformar_senha(senha) != senha_salva) {
        printf("erro: senha incorreta\n");
        return;
    }
    snprintf(usuario_logado, sizeof(usuario_logado), "%s", nome);
    printf("bem-vindo, %s!\n", nome);
}

void cmd_logout()
{
    if (strcmp(usuario_logado, "") == 0) {
        printf("nao ha usuario logado\n");
        return;
    }
    printf("sessao de %s encerrada\n", usuario_logado);
    usuario_logado[0] = '\0';
}

void cmd_quem_sou()
{
    if (strcmp(usuario_logado, "") == 0)
        printf("nenhuma sessao ativa\n");
    else
        printf("%s\n", usuario_logado);
}
