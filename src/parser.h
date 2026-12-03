#ifndef PARSER_H
#define PARSER_H

#define TAM 1000

/* O que a ler_linha devolve */
#define LINHA_OK      1    /* leu a linha */
#define LINHA_ACABOU  0    /* a entrada acabou (Ctrl+D) */
#define LINHA_GRANDE -1    /* a linha nao coube e foi jogada fora */

int ler_linha(char texto[], int tam);
void tirar_enter_e_espacos(char texto[]);
int tirar_aspas(char texto[]);
char *depois_das_palavras(char linha[], int n);
char *separar_ultima_palavra(char texto[]);
int texto_para_numero(char texto[]);

#endif
