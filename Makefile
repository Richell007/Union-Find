CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -O2
 
all: uf
 
uf: main.o uf.o
	$(CC) $(CFLAGS) -o $@ main.o uf.o
 
main.o: main.c uf.h
	$(CC) $(CFLAGS) -c main.c
 
uf.o: uf.c uf.h
	$(CC) $(CFLAGS) -c uf.c
 
clean:
	rm -f uf uf.exe main.o uf.o
 
.PHONY: all clean
 