.PHONY: all clean

all: lab3

clean:
	rm -f lab3 main.o stack.o sort.o

main.o: main.c stack.h
	clang -c -o main.o main.c

stack.o: stack.c stack.h
	clang -c -o stack.o stack.c

sort.o: sort.c stack.h
	clang -c -o sort.o sort.c

lab3: main.o stack.o sort.o
	clang -o lab3 main.o stack.o sort.o