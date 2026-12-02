all: bin 
	gcc src/main.c src/launch.c src/loop.c src/readline.c src/splitline.c -o bin/dsh

bin:
	mkdir bin