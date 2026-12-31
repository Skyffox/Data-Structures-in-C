# Datastructuren

Assignments for the 2017 course *Datastructuren* (Data
Structures), BSc Informatica, University of Amsterdam. The code consists of five
small, independent command-line programs in C11. Each builds one data structure
and uses it to solve a problem:

| Folder | Data structure | What the program does |
| --- | --- | --- |
| `infix2rpn` | Stack | Converts an infix expression to reverse Polish notation (shunting-yard) |
| `insertion_sort` | Linked list | Sorts the numbers on stdin |
| `huffman` | Binary tree | Encodes and decodes text with a prefix code |
| `heaps` | Heap / priority queue | Simulates a doctor's waiting room |
| `bloom` | Bit vector / Bloom filter | Removes duplicate lines from stdin |

## Requirements

The Makefiles expect **Linux**, or WSL on Windows. The programs use nothing but
the standard C library.

- `make` and `clang`. `infix2rpn` and `bloom` ask for `clang` by name; to use GCC
  instead, run `make CC=gcc`.
- AddressSanitizer, which is included with both compilers.

On Ubuntu or Debian:

```bash
sudo apt install make clang
```

Optional, to lint and format: `clang-format` and `cppcheck`.

## How to run

Build each program in its own folder. `make clean` removes the build output again.

### infix2rpn

```bash
cd infix2rpn
make
./infix2rpn "1+2*3"          # 1 2 3 * +
```

Supports digits, letters (treated as functions), `~` (negation), `^ * / + -` and
parentheses. The number of pushes, pops and the maximum stack size go to stderr.
All operators are left-associative, including `^`.

### insertion_sort

```bash
cd insertion_sort
make
./mysort < test.txt
./mysort -u -h 5 < test.txt  # the first 5 unique numbers
```

| Option | Effect |
| --- | --- |
| `-u` | Remove duplicates |
| `-S` | Print the sum of the entire input at the end, whatever the other options remove |
| `-s N` | Keep only multiples of N |
| `-x N` | Remove multiples of N |
| `-h N` | Show only the first N numbers |
| `-t N` | Show only the last N numbers (not together with `-h`) |
| `-3` | Replace 42, 51 and 69 with 666 |

Only non-negative numbers are supported: a minus sign is ignored. A number or sum
above 9223372036854775807 gives an error.

### huffman

```bash
cd huffman
make
echo "abc" | ./encode               # uses the built-in tree ab.c.
echo "hello" | ./encode "he.lo.."   # uses your own tree
echo "abc" | ./encode | ./decode    # abc
```

A tree is written in postfix notation: a letter is a leaf, and a dot joins the two
previous trees. `encode` prints the tree, the code, and a line with the number of
characters, tree nodes and bits, and the size compared to 8 bits per character.
Characters that are not in the tree are left out of the code.

### heaps

```bash
cd heaps
make
printf 'Zoe 30\nAdam 52\n.\n' | ./queue      # Adam is treated first
printf 'Zoe 30\nAdam 52\n.\n' | ./queue -y   # Zoe is treated first
```

The input has one patient per line (`name age`), and a line with a dot ends the
hour. Each hour the first patient in alphabetical order is treated, or the
youngest with `-y`. After ten hours the remaining patients go home.

### bloom

```bash
cd bloom
make
./dups 3 10000 13 17 19 < test.txt
```

The arguments are `<k> <n> <ks>`: the number of hash functions, the size of the
filter in bits, and one seed per hash function. The
number of lines read and printed goes to stderr. A Bloom filter can give false
positives, so a filter that is too small also drops some unique lines.

## Project layout

```text
.
├── bloom/            Bloom filter: bitvec, hash and bloom, plus sample word lists
├── heaps/            Priority queue: array (dynamic array) and heap
├── huffman/          encode and decode, with one file per tree operation
├── infix2rpn/        Expression converter and its stack
├── insertion_sort/   Linked list and the sorting program
├── .clang-format     Code style
├── .gitignore        Files that Git should skip
└── README.md
```

Each assignment folder also has a `Makefile`.
