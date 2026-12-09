#!/bin/sh
# Testes dos comandos: manda uma entrada para o terminal e confere a saida.
# Rodar da pasta do projeto: make testes

TERMINAL="$(pwd)/terminal"
PASTA=$(mktemp -d)     # pasta temporaria, para nao criar arquivos no projeto
cd "$PASTA" || exit 1
PASSOU=0
FALHOU=0

# testar "<o que digitar>" "<o que precisa aparecer na saida>"
testar() {
    saida=$(printf '%b\nsair\n' "$1" | "$TERMINAL")
    if echo "$saida" | grep -qF -- "$2"; then
        PASSOU=$((PASSOU + 1))
    else
        FALHOU=$((FALHOU + 1))
        echo "FALHOU: $1"
        echo "   esperava: $2"
    fi
}

# igual ao testar, mas faz login com a conta ana antes
testar_logado() {
    testar "login ana\n123\n$1" "$2"
}

# cria a conta ana (senha 123), usada nos testes com login
printf 'registrar ana\n123\n123\nsair\n' | "$TERMINAL" > /dev/null

# sem login, so os comandos de conta e a ajuda funcionam
testar "ec ola" "erro: faca login antes"
testar "cesar cifrar -t ABC 3" "erro: faca login antes"
testar "afim cifrar -t ABC 5 8" "erro: faca login antes"
testar "criar msg.txt def" "erro: faca login antes"
testar "cat msg.txt" "erro: faca login antes"
testar "login ana\n123\nlogout\ncesar cifrar -t ABC 3" "erro: faca login antes"

# nucleo
testar "ajuda" "Comandos disponiveis"
testar "ajuda afim" "Exemplo: afim cifrar -t ABC 5 8"
testar "ajuda xyz" "comando desconhecido"
testar_logado "xyz" "comando desconhecido"
testar_logado "ec ola mundo" "ola mundo"
testar_logado 'ec "ola   mundo"' "ola   mundo"
testar_logado "ec" "erro: falta o texto"
testar_logado 'ec "ola' "erro: aspas sem fechar"
testar "ec $(printf '%01200d' 0)" "erro: linha muito grande"
testar_logado "criar msg.txt def\ncat msg.txt" "def"
testar_logado "criar msg.txt" "erro: falta o texto"
testar_logado "criar a/b.txt oi" "erro: nome de arquivo vazio ou invalido"
testar_logado "cat nada.txt" "arquivo nao encontrado"

# cifra de Cesar
testar_logado "cesar cifrar -t ABC 3" "DEF"
testar_logado "cesar decifrar -t DEF 3" "ABC"
testar_logado 'cesar cifrar -t "Ola, Mundo! XYZ 123" 3' "Rod, Pxqgr! ABC 123"
testar_logado "cesar cifrar -t ABC 26" "erro: a chave precisa ser um numero de 0 a 25"
testar_logado "cesar cifrar -t ABC x" "erro: a chave precisa ser um numero de 0 a 25"
testar_logado "cesar cifrar -t ABC" "erro: faltam argumentos"
testar_logado "cesar cifrar -x ABC 3" "erro: use -t para texto ou -f para arquivo"
testar_logado "cesar cifrar -f nada.txt 3" "arquivo nao encontrado"
testar_logado "criar m.txt Ataque ao amanhecer\ncesar cifrar -f m.txt 7\ncesar decifrar -f m.txt.cifrado 7\ncat m.txt.cifrado.decifrado" "Ataque ao amanhecer"

# cifra afim
testar_logado "afim cifrar -t ABC 5 8" "INS"
testar_logado "afim decifrar -t INS 5 8" "ABC"
testar_logado 'afim cifrar -t "Ola, Mundo!" 7 3' "Xcd, Jnqyx!"
testar_logado "afim cifrar -t ABC 2 8" "erro: a precisa ser"
testar_logado "afim cifrar -t ABC 13 8" "erro: a precisa ser"
testar_logado "afim cifrar -t ABC 5 26" "erro: b precisa ser um numero de 0 a 25"
testar_logado "afim cifrar -t ABC 5" "erro: faltam argumentos"
testar_logado "afim cifrar -t ABC x 8" "erro: a precisa ser"
testar_logado "afim trocar -t ABC 5 8" "erro: use cifrar ou decifrar"
testar_logado "afim cifrar -x ABC 5 8" "erro: use -t para texto ou -f para arquivo"
testar_logado "afim cifrar -f nada.txt 5 8" "arquivo nao encontrado"
testar_logado "criar a.txt Ataque ao amanhecer\nafim cifrar -f a.txt 7 3\nafim decifrar -f a.txt.cifrado 7 3\ncat a.txt.cifrado.decifrado" "Ataque ao amanhecer"

# usuarios e sessao (a conta ana foi criada no comeco)
testar "registrar bia\n456\n456" "usuario bia cadastrado"
testar "registrar ana\n123\n123" "erro: o usuario ana ja existe"
testar "registrar" "erro: nome invalido"
testar "registrar caio\n123\n456" "erro: as senhas sao diferentes"
testar "login ana\n123\nquem-sou" "ana> ana"
testar "login ana\nerrada" "erro: senha incorreta"
testar "login ze" "erro: usuario nao existe"
testar "login ana\n123\nlogout" "sessao de ana encerrada"
testar "logout" "nao ha usuario logado"
testar "quem-sou" "nenhuma sessao ativa"

# a senha nao pode estar em texto puro no arquivo
if grep -q "123" usuarios.txt; then
    FALHOU=$((FALHOU + 1))
    echo "FALHOU: a senha aparece em usuarios.txt"
else
    PASSOU=$((PASSOU + 1))
fi

cd - > /dev/null
rm -rf "$PASTA"
echo "testes dos comandos: $PASSOU passaram, $FALHOU falharam"
[ "$FALHOU" -eq 0 ]
