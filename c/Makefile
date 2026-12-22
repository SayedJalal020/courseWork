# Makefile for examples week10

all:	row_reduce_thr row_reduce cond-wait timed-wait 
CC=gcc
CFLAGS=-g -lpthread 

timed-wait:	timed-wait.c
	gcc ${CFLAGS} -o timed-wait timed-wait.c

cond-wait:	cond-wait.c
	gcc ${CFLAGS} -o cond-wait cond-wait.c

row_reduce:	row_reduce.cpp
	g++ -g row_reduce.cpp -o row_reduce 

row_reduce_thr:	row_reduce_thr.c
	${CC} ${CFLAGS} row_reduce_thr.c -o row_reduce_thr -lm

clean:
	rm -f *.o row_reduce_thr row_reduce cond-wait timed-wait
