FONTES = src/main.c src/parser.c src/comandos.c src/cesar.c src/afim.c src/usuarios.c

terminal: $(FONTES)
	gcc -Wall -o terminal $(FONTES)
