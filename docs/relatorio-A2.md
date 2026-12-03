# Relatório: Entrega A2

Projeto Integrador II, Cibersegurança e Criptografia. PUC-Campinas. Prof. Dr. Felix Carvalho Rodrigues.

Integrantes: Lucas Uchida (RA 26007916) e Yuri Lopes (RA 26004182)

Repositório: https://github.com/lucasuchida11/terminal-pi2

## O que fizemos

- **Usuários e sessão:** `registrar`, `login`, `logout` e `quem-sou` (`src/usuarios.c`). As contas ficam em `usuarios.txt`, e a senha é guardada transformada em um número (`h = h * 33 + letra`), nunca como foi digitada.
- **Cifra afim:** `afim cifrar|decifrar -t|-f ... <a> <b>` (`src/cifras.c`), no mesmo formato da `cesar`. As duas cifras ficam no mesmo arquivo e usam as mesmas funções, porque a César é a afim com `a = 1`.
- **Correções da A1:** `snprintf` no lugar de `strcpy`/`sprintf`, `fopen` conferido antes de gravar, linhas com mais de 998 caracteres recusadas, erro para aspas sem fechar, exemplo no `ajuda <comando>` e testes automáticos (`make testes`).
- **Simplificação:** as duas cifras usam as mesmas funções (`trocar_letra` e `cifrar_entrada`), a ajuda virou uma tabela com uma linha por comando, `buscar_usuario` não usa mais ponteiro, os números repetidos ganharam nomes (`LINHA_OK`, `LINHA_GRANDE`, `TAM_SENHA`...) e `tirar_enter` virou `tirar_enter_e_espacos`. O comportamento do terminal não mudou: os testes dos comandos passam sem nenhuma alteração.

## Cifra afim

Com as letras de A = 0 até Z = 25 e a chave `a b`:

- cifrar: `C = (a·P + b) mod 26`
- decifrar: `P = a⁻¹·(C − b) mod 26`, onde `a⁻¹` é o número que faz `a · a⁻¹ mod 26 = 1`

O `a` precisa ser coprimo de 26 (1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23 ou 25), senão duas letras viram a mesma e não dá para decifrar. O `b` vai de 0 a 25.

**Por que escolhemos:** é a continuação da César (com `a = 1` ela é igual à César), usa a mesma conta de `mod 26` e cabe no mesmo formato de comando.

**Limites:** tem 312 chaves (12 valores de `a` × 26 de `b`), contra 26 da César, mas ainda dá para testar todas rapidamente. E, como a César, uma letra sempre vira a mesma letra, então dá para quebrar com análise de frequência.

## Testes

`make testes` roda 34 testes das funções (`tests/testes.c`) e 45 testes dos comandos (`tests/testes_comandos.sh`), incluindo os casos de erro. Todos passam.

| Entrada | Resultado |
|---|---|
| `afim cifrar -t ABC 5 8` | `INS` |
| `afim decifrar -t INS 5 8` | `ABC` |
| `afim cifrar -t ABC 2 8` | erro: `a` precisa ser coprimo de 26 |
| `afim cifrar -t ABC 5 26` | erro: `b` precisa ser de 0 a 25 |
| `registrar ana` (senhas iguais) | `usuario ana cadastrado` |
| `registrar bia` (senhas diferentes) | `erro: as senhas sao diferentes` |
| `login ana` com senha errada | `erro: senha incorreta` |
| `logout` sem sessão | `nao ha usuario logado` |
| `ec "ola` | `erro: aspas sem fechar` |
