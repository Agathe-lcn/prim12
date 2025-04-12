CC=gcc -Wall -Wextra -std=c99
OBJ=obj/board.o obj/player.o obj/card.o obj/interface.o obj/main.o obj/probabiliste.o obj/experience1.o obj/experience2.o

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
obj/probabiliste.o: research_32/experiments/probabiliste.h include/board.h include/player.h include/card.h research_32/experiments/probabiliste.c
	$(CC) -c research_32/experiments/probabiliste.c -o $@

obj/experience1.o: include/interface.h include/board.h include/player.h include/card.h src/experience1.c
	$(CC) -c src/experience1.c -o $@

obj/experience2.o: include/interface.h include/board.h include/player.h include/card.h src/experience2.c
	$(CC) -c src/experience2.c -o $@

prog: $(OBJ)
		$(CC) -o $@ $^