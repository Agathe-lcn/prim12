CC=gcc -Wall -Wextra -std=c99
OBJ=obj/board.o obj/player.o obj/card.o obj/interface.o 

all: prog

obj/board.o: include/card.h include/player.h include/board.h 
	$(CC) -c src/board.c 
obj/player.o: include/player.h include/card.h 
	$(CC) -c src/player.c 
obj/card.o: include/card.h 
	$(CC) -c src/card.c
obj/interface.o: include/interface.h include/board.h include/player.h include/card.h 
	$(CC) -c src/interface.c 

prog: $(OBJ)
		$(CC) -o $@ $^