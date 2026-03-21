build: main.cpp
	g++ -Wall main.cpp -o main -lraylib -llua -O0 -g --debug -fsanitize=address

clean:
	rm -rf main

run: build
	./main main.lua

PHONY: build
