CC=gcc -Wall -Wextra -std=c99
OBJ=obj/board.o obj/player.o obj/card.o obj/interface.o obj/main.o

all: prog

obj/board.o: include/card.h include/player.h include/board.h src/board.c
	$(CC) -c src/board.c -o $@
obj/player.o: include/player.h include/card.h src/player.c
	$(CC) -c src/player.c -o $@
obj/card.o: include/card.h src/card.c
	$(CC) -c src/card.c -o $@
obj/interface.o: include/interface.h include/board.h include/player.h include/card.h src/interface.c
	$(CC) -c src/interface.c -o $@
obj/main.o: include/interface.h include/board.h include/player.h include/card.h src/main.c
	$(CC) -c src/main.c -o $@

main_gui: obj/board.o obj/player.o obj/card.o obj/interface.o src/main_gui.c
	gcc -Wall -Wextra -std=c99 -o bin/main_gui obj/board.o obj/player.o obj/card.o obj/interface.o src/main_gui.c -lSDL2 -lSDL2_ttf

prog: $(OBJ)
	gcc -Wall -Wextra -std=c99 -o bin/prog $(OBJ)