CC = cc
CFLAGS = -Wall -Wextra -Iinclude -O2

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,out/obj/%.o,$(SRC))

TARGET = out/main

all: $(TARGET)

$(TARGET): $(OBJ) | out
	$(CC) $(OBJ) -o $(TARGET) $(LDFLAGS)

out/obj/%.o: src/%.c | out/obj
	$(CC) $(CFLAGS) -c $< -o $@

out:
	mkdir out

out/obj:
	mkdir out\obj

ifeq ($(OS),Windows_NT)
clean:
	rmdir /s /q out
else
clean:
	rm -rf out
endif