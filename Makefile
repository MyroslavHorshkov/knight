CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude
LIBS = -lSDL2

SRC_KNIGHT = src/knight.c
SRC_MAIN = main/main.c

OBJ_KNIGHT = src/knight.o
OBJ_MAIN = main/main.o
OBJS = $(OBJ_KNIGHT) $(OBJ_MAIN)

TARGET = knight_tour

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

$(OBJ_KNIGHT): $(SRC_KNIGHT) include/knight.h
	$(CC) $(CFLAGS) -c $(SRC_KNIGHT) -o $(OBJ_KNIGHT)

$(OBJ_MAIN): $(SRC_MAIN) include/knight.h
	$(CC) $(CFLAGS) -c $(SRC_MAIN) -o $(OBJ_MAIN)

clean:
	rm -f $(OBJ_KNIGHT) $(OBJ_MAIN) $(TARGET)

.PHONY: all clean