FONTES = src/main.c src/parser.c src/comandos.c src/cesar.c src/afim.c src/usuarios.c

terminal: $(FONTES)
	gcc -Wall -o terminal $(FONTES)

.PHONY: testes
testes: terminal
	gcc -Wall -o testes tests/testes.c src/parser.c src/cesar.c src/afim.c src/usuarios.c
	./testes
	sh tests/testes_comandos.sh
