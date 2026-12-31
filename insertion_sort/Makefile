#CC = clang
#CC = gcc

CFLAGS = -std=c11 -g3 -fsanitize=address -Wall -Wextra
LDFLAGS = -fsanitize=address

PROG = mysort

all: $(PROG)

list.o main.o: list.h

mysort: main.o list.o
	$(CC) -o $@ $^ $(LDFLAGS)

clean:
	rm -f *.o $(PROG)
