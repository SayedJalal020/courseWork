CXX := g++
CC  := gcc
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
CFLAGS   := -std=c17   -Wall -Wextra -O2

all: lab1 xwin89

lab1: lab1.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

lab1-c: lab1.c
	$(CC) $(CFLAGS) -o $@ $<

xwin89: xwin89.c
	$(CC) $(CFLAGS) -o $@ $< -lX11

clean:
	rm -f lab1 lab1-c xwin89
