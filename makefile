CC=g++
CFLAGS=-lraylib -lm -lGL -L./ -lspworks

all:
	$(CC) main.cpp $(CFLAGS) -o main.out
