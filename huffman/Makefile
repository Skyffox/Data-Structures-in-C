all: encode decode

clean:
	rm -f encode decode
	rm -f *.o *~

CFLAGS = -fsanitize=address -std=c11 -g3 -Wall -Wextra
LDFLAGS = -fsanitize=address -g3

SOURCES = \
	read_data.c load_tree.c \
	print_tree.c compute_code_table.c encode_data.c \
	count_tree.c make_tree.c fixed_tree.c print_code.c stack.c

HEADERS = huffman.h stack.h

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $<

encode: encode.o $(SOURCES:.c=.o)
	$(CC) $(LDFLAGS) -o $@ $^

decode: decode.o $(SOURCES:.c=.o)
	$(CC) $(LDFLAGS) -o $@ $^
