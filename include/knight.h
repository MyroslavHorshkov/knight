#ifndef KNIGHT_H
#define KNIGHT_H

#include <stdbool.h>

#define BOARD_SIZE 5

typedef void (*RenderCallback)(int board[BOARD_SIZE][BOARD_SIZE]);

void init_board(int board[BOARD_SIZE][BOARD_SIZE]);
bool solve_knight_tour(int board[BOARD_SIZE][BOARD_SIZE], int curr_x, int curr_y, int move_count, RenderCallback callback);
bool is_valid_move(int board[BOARD_SIZE][BOARD_SIZE], int x, int y);

#endif