build: main.cpp
	g++ -Wall main.cpp -o main -lraylib -O0 -g --debug -fsanitize=address -llua++5.4

clean:
	rm -rf main

run: build
	./main main.lua

PHONY: build
