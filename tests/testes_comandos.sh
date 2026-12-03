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

# nucleo
testar "ajuda" "Comandos disponiveis"
testar "ajuda afim" "Exemplo: afim cifrar -t ABC 5 8"
testar "ajuda xyz" "comando desconhecido"
testar "xyz" "comando desconhecido"
testar "ec ola mundo" "ola mundo"
testar 'ec "ola   mundo"' "ola   mundo"
testar "ec" "erro: falta o texto"
testar 'ec "ola' "erro: aspas sem fechar"
testar "ec $(printf '%01200d' 0)" "erro: linha muito grande"
testar "criar msg.txt def\ncat msg.txt" "def"
testar "criar msg.txt" "erro: falta o texto"
testar "criar a/b.txt oi" "erro: nome de arquivo vazio ou invalido"
testar "cat nada.txt" "arquivo nao encontrado"

# cifra de Cesar
testar "cesar cifrar -t ABC 3" "DEF"
testar "cesar decifrar -t DEF 3" "ABC"
testar 'cesar cifrar -t "Ola, Mundo! XYZ 123" 3' "Rod, Pxqgr! ABC 123"
testar "cesar cifrar -t ABC 26" "erro: a chave precisa ser um numero de 0 a 25"
testar "cesar cifrar -t ABC x" "erro: a chave precisa ser um numero de 0 a 25"
testar "cesar cifrar -t ABC" "erro: faltam argumentos"
testar "cesar cifrar -x ABC 3" "erro: use -t para texto ou -f para arquivo"
testar "cesar cifrar -f nada.txt 3" "arquivo nao encontrado"
testar "criar m.txt Ataque ao amanhecer\ncesar cifrar -f m.txt 7\ncesar decifrar -f m.txt.cifrado 7\ncat m.txt.cifrado.decifrado" "Ataque ao amanhecer"

# cifra afim
testar "afim cifrar -t ABC 5 8" "INS"
testar "afim decifrar -t INS 5 8" "ABC"
testar 'afim cifrar -t "Ola, Mundo!" 7 3' "Xcd, Jnqyx!"
testar "afim cifrar -t ABC 2 8" "erro: a precisa ser"
testar "afim cifrar -t ABC 13 8" "erro: a precisa ser"
testar "afim cifrar -t ABC 5 26" "erro: b precisa ser um numero de 0 a 25"
testar "afim cifrar -t ABC 5" "erro: faltam argumentos"
testar "afim cifrar -t ABC x 8" "erro: a precisa ser"
testar "afim trocar -t ABC 5 8" "erro: use cifrar ou decifrar"
testar "afim cifrar -x ABC 5 8" "erro: use -t para texto ou -f para arquivo"
testar "afim cifrar -f nada.txt 5 8" "arquivo nao encontrado"
testar "criar a.txt Ataque ao amanhecer\nafim cifrar -f a.txt 7 3\nafim decifrar -f a.txt.cifrado 7 3\ncat a.txt.cifrado.decifrado" "Ataque ao amanhecer"

# usuarios e sessao (a ordem importa: o primeiro cria a conta ana)
testar "registrar ana\n123\n123" "usuario ana cadastrado"
testar "registrar ana\n123\n123" "erro: o usuario ana ja existe"
testar "registrar" "erro: nome invalido"
testar "registrar bia\n123\n456" "erro: as senhas sao diferentes"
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
