# Makefile for examples week09

all:	maptest maptest2 test-vm
CC=gcc
CFLAGS=-lpthread 

maptest:	maptest.c
	${CC} ${CFLAGS} maptest.c -o maptest 

maptest2:	maptest2.c
	${CC} ${CFLAGS} maptest2.c -o maptest2 

test-vm:	test-vm.c
	${CC} -g ${CFLAGS} test-vm.c -o test-vm 

clean:
	rm -f *.o maptest maptest2 test-vm
