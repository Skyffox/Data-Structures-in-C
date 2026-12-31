CC = clang

CFLAGS = -fsanitize=address -std=c11 -g3 -Wall -Wextra
LD_FLAGS= -fsanitize=address -lm

PROG = dups

all: $(PROG)

bitvec.o: bitvec.h
hash.o: hash.h
bloom.o main.o: bloom.h bitvec.h hash.h

dups: bitvec.o bloom.o main.o hash.o
	$(CC) -o $@  $^ $(LD_FLAGS)

clean:
	rm -f *.o $(PROG)
