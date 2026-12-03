#ifndef PARSER_H
#define PARSER_H

#define TAM 1000

int ler_linha(char texto[], int tam);
void tirar_enter(char texto[]);
int tirar_aspas(char texto[]);
char *depois_das_palavras(char linha[], int n);
char *separar_ultima_palavra(char texto[]);
int texto_para_numero(char texto[]);

#endif
