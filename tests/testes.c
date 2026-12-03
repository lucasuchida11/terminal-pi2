/* Testes das funcoes do parser, das cifras e da senha.
   Rodar: make testes */
#include <stdio.h>
#include <string.h>
#include "../src/parser.h"
#include "../src/cesar.h"
#include "../src/afim.h"
#include "../src/usuarios.h"

int passou = 0, falhou = 0;

/* Conta o teste como certo ou errado e avisa quando errar */
void testar(int certo, char nome[])
{
    if (certo)
        passou++;
    else {
        falhou++;
        printf("FALHOU: %s\n", nome);
    }
}

/* Coloca um texto dentro de t (t tem 100 posicoes) */
void colocar(char t[], char texto[])
{
    snprintf(t, 100, "%s", texto);
}

/* Aplica a cesar em um texto inteiro */
void cesar_texto(char t[], int k)
{
    int i;
    for (i = 0; t[i] != '\0'; i++)
        t[i] = cesar_letra(t[i], k);
}

/* Aplica a afim em um texto inteiro */
void afim_texto(char t[], int a, int b, int decifrar)
{
    int i;
    for (i = 0; t[i] != '\0'; i++) {
        if (decifrar)
            t[i] = afim_decifrar_letra(t[i], inverso_mod26(a), b);
        else
            t[i] = afim_cifrar_letra(t[i], a, b);
    }
}

int main()
{
    char t[100];
    char *p;
    int a, b, x, certo;

    /* ---------- parser ---------- */
    colocar(t, "ola\r\n");
    tirar_enter(t);
    testar(strcmp(t, "ola") == 0, "tirar_enter tira \\r\\n");

    colocar(t, "ola   ");
    tirar_enter(t);
    testar(strcmp(t, "ola") == 0, "tirar_enter tira espacos do fim");

    colocar(t, "\"ola mundo\"");
    testar(tirar_aspas(t) == 1 && strcmp(t, "ola mundo") == 0, "tirar_aspas tira as aspas");

    colocar(t, "ola");
    testar(tirar_aspas(t) == 1 && strcmp(t, "ola") == 0, "tirar_aspas sem aspas nao muda");

    colocar(t, "\"ola");
    testar(tirar_aspas(t) == 0, "tirar_aspas recusa aspas sem fechar");

    colocar(t, "\"");
    testar(tirar_aspas(t) == 0, "tirar_aspas recusa uma aspa sozinha");

    colocar(t, "criar a.txt ola mundo");
    testar(strcmp(depois_das_palavras(t, 2), "ola mundo") == 0, "depois_das_palavras pula 2");

    colocar(t, "ec");
    testar(strcmp(depois_das_palavras(t, 1), "") == 0, "depois_das_palavras sem texto");

    colocar(t, "ABC 5 8");
    p = separar_ultima_palavra(t);
    testar(p != NULL && strcmp(p, "8") == 0 && strcmp(t, "ABC 5") == 0, "separar_ultima_palavra");

    colocar(t, "ABC");
    testar(separar_ultima_palavra(t) == NULL, "separar_ultima_palavra com uma palavra");

    testar(texto_para_numero("25") == 25, "texto_para_numero 25");
    testar(texto_para_numero("0") == 0, "texto_para_numero 0");
    testar(texto_para_numero("") == -1, "texto_para_numero vazio");
    testar(texto_para_numero("abc") == -1, "texto_para_numero letras");
    testar(texto_para_numero("-3") == -1, "texto_para_numero negativo");
    testar(texto_para_numero("99999") == -1, "texto_para_numero grande demais");

    /* ---------- cifra de Cesar ---------- */
    colocar(t, "ABC");
    cesar_texto(t, 3);
    testar(strcmp(t, "DEF") == 0, "cesar ABC 3 = DEF");

    colocar(t, "xyz");
    cesar_texto(t, 3);
    testar(strcmp(t, "abc") == 0, "cesar xyz 3 = abc (da a volta)");

    colocar(t, "Ola, Mundo! 123");
    cesar_texto(t, 3);
    testar(strcmp(t, "Rod, Pxqgr! 123") == 0, "cesar mantem pontuacao e numeros");

    cesar_texto(t, 26 - 3);
    testar(strcmp(t, "Ola, Mundo! 123") == 0, "cesar decifrar volta ao original");

    /* ---------- cifra afim ---------- */
    testar(inverso_mod26(1) == 1, "inverso de 1 e 1");
    testar(inverso_mod26(5) == 21, "inverso de 5 e 21");
    testar(inverso_mod26(7) == 15, "inverso de 7 e 15");
    testar(inverso_mod26(2) == -1, "2 nao tem inverso");
    testar(inverso_mod26(13) == -1, "13 nao tem inverso");

    colocar(t, "ABC");
    afim_texto(t, 5, 8, 0);
    testar(strcmp(t, "INS") == 0, "afim ABC 5 8 = INS");

    afim_texto(t, 5, 8, 1);
    testar(strcmp(t, "ABC") == 0, "afim decifrar INS 5 8 = ABC");

    colocar(t, "xyz");
    afim_texto(t, 1, 3, 0);
    testar(strcmp(t, "abc") == 0, "afim xyz 1 3 = abc (da a volta)");

    colocar(t, "Ola, Mundo! 123");
    afim_texto(t, 5, 8, 0);
    testar(strcmp(t, "Ali, Qevxa! 123") == 0, "afim mantem pontuacao e numeros");

    colocar(t, "AFFINE CIPHER");
    afim_texto(t, 5, 8, 0);
    testar(strcmp(t, "IHHWVC SWFRCP") == 0, "afim AFFINE CIPHER 5 8");

    colocar(t, "Ola, Mundo! 123");
    afim_texto(t, 7, 3, 0);
    afim_texto(t, 7, 3, 1);
    testar(strcmp(t, "Ola, Mundo! 123") == 0, "afim cifrar e decifrar volta ao original");

    /* testa todas as chaves validas com todas as letras */
    certo = 1;
    for (a = 1; a < 26; a++) {
        if (inverso_mod26(a) == -1)
            continue;
        for (b = 0; b < 26; b++) {
            for (x = 0; x < 26; x++) {
                char c = afim_cifrar_letra('A' + x, a, b);
                if (afim_decifrar_letra(c, inverso_mod26(a), b) != 'A' + x)
                    certo = 0;
            }
        }
    }
    testar(certo, "afim funciona com todas as chaves validas");

    /* ---------- senha ---------- */
    testar(transformar_senha("abc") == transformar_senha("abc"), "mesma senha da o mesmo numero");
    testar(transformar_senha("abc") != transformar_senha("abd"), "senhas diferentes dao numeros diferentes");

    printf("testes das funcoes: %d passaram, %d falharam\n", passou, falhou);
    return falhou > 0;
}
