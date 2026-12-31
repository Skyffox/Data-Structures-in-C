CC = clang
#CC = gcc

CFLAGS = -std=c11 -g3 -fsanitize=address -Wall -Wextra
LDFLAGS = -fsanitize=address

PROG = infix2rpn

all: $(PROG)

stack.o infix2rpn.o: stack.h

infix2rpn: infix2rpn.o stack.o
	$(CC) -o $@ $^ $(LDFLAGS)

clean:
	rm -f *~ *.o $(PROG)
