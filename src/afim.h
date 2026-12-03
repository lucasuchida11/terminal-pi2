#ifndef AFIM_H
#define AFIM_H

int inverso_mod26(int a);
char afim_cifrar_letra(char c, int a, int b);
char afim_decifrar_letra(char c, int a_inv, int b);
void cmd_afim(char linha[]);

#endif
