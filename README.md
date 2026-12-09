# Terminal PI2

Terminal simples feito em C para o Projeto Integrador II (Cibersegurança e Criptografia) da PUC-Campinas.

**Repositório:** https://github.com/lucasuchida11/terminal-pi2

**Integrantes:** Lucas Uchida e Yuri Lopes

## Como compilar e rodar

```bash
gcc -Wall -o terminal src/main.c src/parser.c src/comandos.c src/cifras.c src/usuarios.c
./terminal
```

Se tiver o `make` instalado, basta rodar `make`. No Windows, rode `terminal.exe`.

## Como rodar os testes

```bash
make testes
```

Isso roda `tests/testes.c` (testa as funções do parser, das cifras e da senha) e `tests/testes_comandos.sh` (manda comandos para o terminal e confere a saída, inclusive os casos de erro).

## Comandos

**É obrigatório fazer login para usar o terminal.** Sem login, só funcionam `ajuda`, `sair`, `registrar`, `login`, `logout` e `quem-sou`. Os outros comandos mostram `erro: faca login antes`.

| Comando | O que faz | Limites e erros |
|---|---|---|
| `ajuda` | Lista os comandos | — |
| `ajuda <comando>` | Mostra o uso e um exemplo do comando | Comando que não existe: `comando desconhecido` |
| `sair` | Fecha a sessão (se tiver) e o terminal | — |
| `ec <texto>` | Repete o texto na tela | Falta o texto; aspas sem fechar |
| `criar <arquivo> <texto>` | Cria o arquivo com o texto (se já existir, substitui) | Nome vazio ou com `/` ou `\`; falta o texto; aspas sem fechar |
| `cat <arquivo>` | Mostra o que tem no arquivo | `arquivo nao encontrado` |
| `cesar cifrar -t <texto> <k>` | Cifra o texto com a cifra de César | `k` de 0 a 25 |
| `cesar decifrar -t <texto> <k>` | Decifra o texto | `k` de 0 a 25 |
| `cesar cifrar -f <arquivo> <k>` | Cifra o arquivo e salva em `<arquivo>.cifrado` | Arquivo não encontrado |
| `cesar decifrar -f <arquivo> <k>` | Decifra o arquivo e salva em `<arquivo>.decifrado` | Arquivo não encontrado |
| `afim cifrar -t <texto> <a> <b>` | Cifra o texto com a cifra afim | `a` coprimo de 26; `b` de 0 a 25 |
| `afim decifrar -t <texto> <a> <b>` | Decifra o texto | Igual ao de cima |
| `afim cifrar -f <arquivo> <a> <b>` | Cifra o arquivo e salva em `<arquivo>.cifrado` | Arquivo não encontrado |
| `afim decifrar -f <arquivo> <a> <b>` | Decifra o arquivo e salva em `<arquivo>.decifrado` | Arquivo não encontrado |
| `registrar <usuario>` | Cria uma conta (pede a senha duas vezes) | Nome vazio, com espaço ou com mais de 30 letras; usuário já existe; senhas diferentes; senha vazia |
| `login <usuario>` | Entra na conta | Usuário não existe; senha incorreta; já tem alguém logado |
| `logout` | Sai da conta | `nao ha usuario logado` |
| `quem-sou` | Mostra quem está logado | Sem sessão: `nenhuma sessao ativa` |

**Limites gerais:**

- A linha digitada pode ter até 998 caracteres. Se passar disso, o terminal mostra `erro: linha muito grande` e ignora a linha inteira.
- Texto com espaços pode ir entre aspas: `ec "ola   mundo"`. Se o texto começar com aspas, precisa terminar com aspas, senão aparece `erro: aspas sem fechar`.
- A senha pode ter até 98 caracteres.
- As cifras só mudam as letras de A a Z (sem acento). Maiúsculas continuam maiúsculas, e espaços, números, pontuação e letras acentuadas não mudam.
- Os valores de `a` aceitos na cifra afim são: 1, 3, 5, 7, 9, 11, 15, 17, 19, 21, 23 e 25.

## Exemplo

```
> cesar cifrar -t ABC 3
erro: faca login antes. Use: login <usuario> (ou registrar <usuario>)
> registrar ana
senha: 
repita a senha: 
usuario ana cadastrado
> login ana
senha: 
bem-vindo, ana!
ana> afim cifrar -t ABC 5 8
INS
ana> afim decifrar -t INS 5 8
ABC
ana> criar msg.txt Ataque ao amanhecer
arquivo msg.txt criado
ana> cesar cifrar -f msg.txt 3
resultado salvo em msg.txt.cifrado
ana> cat msg.txt.cifrado
Dwdtxh dr dpdqkhfhu
ana> quem-sou
ana
ana> sair
sessao de ana encerrada
ate logo!
```

## Como funciona

O código fica na pasta `src/`, separado por assunto:

| Arquivo | O que tem |
|---|---|
| `main.c` | O laço principal que lê a linha e chama o comando |
| `parser.c` / `parser.h` | Funções para tratar a linha: `ler_linha`, `tirar_enter_e_espacos`, `tirar_aspas`, `depois_das_palavras`, `separar_ultima_palavra` e `texto_para_numero` |
| `comandos.c` / `comandos.h` | Os comandos `ajuda`, `ec`, `criar` e `cat` (a ajuda fica numa tabela, uma linha por comando) |
| `cifras.c` / `cifras.h` | A cifra de César e a cifra afim (`trocar_letra`, `inverso_mod26`, `cesar` e `afim`) |
| `usuarios.c` / `usuarios.h` | `registrar`, `login`, `logout` e `quem-sou` |

- O `main` fica num laço: mostra o `>`, lê a linha com `ler_linha`, pega a primeira palavra com `sscanf` e usa `if/else` para chamar a função do comando.
- **Login obrigatório:** antes de chamar o comando, o `main` confere se tem alguém logado (`usuario_logado` diferente de `""`). Se ninguém estiver logado e o comando não for um dos liberados (a função `comando_sem_login` diz quais são), o terminal mostra o erro e não roda o comando.
- **Cifra afim:** cada letra é multiplicada por `a` e somada com `b`: `C = (a·P + b) mod 26`. Para decifrar: `P = a⁻¹·(C − b) mod 26`, onde `a⁻¹` é o inverso de `a` (o número que faz `a · a⁻¹ mod 26 = 1`). A função `inverso_mod26` testa os números de 1 a 25 até achar o inverso. Se não achar, `a` não é coprimo de 26 e a chave é recusada, porque daria para duas letras virarem a mesma.
- **Cifra de César:** cada letra anda `k` posições no alfabeto: `C = (P + k) mod 26`. Isso é a cifra afim com `a = 1` e `b = k`, então o comando `cesar` usa as mesmas funções da afim. A função `trocar_letra` faz a conta de uma letra, e a `cifrar_entrada` aplica a cifra no texto (`-t`) ou no arquivo (`-f`).
- **Senhas:** ficam em `usuarios.txt`, mas nunca como foram digitadas. A função `transformar_senha` transforma a senha em um número (`h = h * 33 + letra`), e é esse número que é salvo. No login, a senha digitada passa pela mesma conta, e os números são comparados.
