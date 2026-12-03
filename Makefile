FONTES = src/main.c src/parser.c src/comandos.c src/cifras.c src/usuarios.c

terminal: $(FONTES)
	gcc -Wall -o terminal $(FONTES)

.PHONY: testes
testes: terminal
	gcc -Wall -o testes tests/testes.c src/parser.c src/cifras.c src/usuarios.c
	./testes
	sh tests/testes_comandos.sh
