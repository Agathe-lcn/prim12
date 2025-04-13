CC=gcc -Wall -Wextra -std=c99
OBJ=obj/board.o obj/player.o obj/card.o obj/interface.o # obj/main.o obj/experiments.o obj/experience1.o

all: prog prog_experiments prog_experience1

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
obj/experiments.o: research_32/experiments/experiments.c research_32/experiments/probabiliste.h include/board.h include/player.h include/card.h include/interface.h
	$(CC) -c research_32/experiments/experiments.c -o $@

obj/experience1.o: research_32/experiments/experience1.c include/board.h include/player.h include/card.h include/interface.h
	$(CC) -c research_32/experiments/experience1.c -o $@

prog: obj/main.o $(OBJ)
	$(CC) -o bin/prog obj/main.o $(OBJ)

prog_experiments: obj/experiments.o obj/board.o obj/player.o obj/card.o obj/interface.o obj/probabiliste.o
	$(CC) -o bin/prog_experiments obj/experiments.o obj/board.o obj/player.o obj/card.o obj/interface.o obj/probabiliste.o

prog_experience1: obj/experience1.o obj/board.o obj/player.o obj/card.o obj/interface.o obj/probabiliste.o
	$(CC) -o bin/prog_experience1 obj/experience1.o obj/board.o obj/player.o obj/card.o obj/interface.o obj/probabiliste.o