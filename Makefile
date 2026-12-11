CC = gcc
CFLAGS = -std=c23 -Wall -Wextra -Iinclude

quoridor.exe: main.o src/init.o src/print.o src/moves.o src/path.o src/input.o
	$(CC) main.o src/init.o src/print.o src/moves.o src/path.o src/input.o -o quoridor.exe

main.o: main.c include/init.h include/print.h include/moves.h include/input.h
	$(CC) $(CFLAGS) -c main.c -o main.o

src/init.o: src/init.c include/init.h
	$(CC) $(CFLAGS) -c src/init.c -o src/init.o

src/print.o: src/print.c include/print.h include/init.h
	$(CC) $(CFLAGS) -c src/print.c -o src/print.o

src/moves.o: src/moves.c include/moves.h include/init.h
	$(CC) $(CFLAGS) -c src/moves.c -o src/moves.o

src/path.o: src/path.c include/path.h include/init.h
	$(CC) $(CFLAGS) -c src/path.c -o src/path.o

src/input.o: src/input.c include/input.h include/path.h include/init.h
	$(CC) $(CFLAGS) -c src/input.c -o src/input.o
