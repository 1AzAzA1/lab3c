.PHONY:all

all: lab3c

main.o: main.c queue.h sort.h
	clang -c main.c -o main.o

queue.o: queue.c queue.h
	clang -c queue.c -o queue.o

sort.o: sort.c sort.h queue.h
	clang -c sort.c -o sort.o
	
lab3c: main.o queue.o sort.o
	clang main.o queue.o sort.o -o lab3c