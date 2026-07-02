TARGET=maze_beauty
SRC=main.c
LIB=-lraylib -lm

$(TARGET): build $(SRC)
	gcc main.c -o bin/$(TARGET) $(LIB)

debug: build $(SRC)
	gcc main.c -o bin/debug $(LIB) -g

profile: build $(SRC)
	gcc main.c -o bin/profile $(LIB) -pg

build:
	mkdir -p bin
