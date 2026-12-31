#CC = clang

CFLAGS = -fsanitize=address -std=c11 -g3 -Wall -Wextra
LD_FLAGS= -fsanitize=address

PROG = queue

all: $(PROG)

heap.o main.o: prioq.h array.h
array.o: array.h

queue: heap.o main.o array.o
	$(CC) -o $@  $^ $(LD_FLAGS)

clean:
	rm -f *.o $(PROG)
