#include "knight.h"
#include <stddef.h>

static const int dx[] = {2, 1, -1, -2, -2, -1, 1, 2};
static const int dy[] = {1, 2, 2, 1, -1, -2, -2, -1};

void init_board(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            board[i][j] = -1;
}

bool is_valid_move(int board[BOARD_SIZE][BOARD_SIZE], int x, int y) {
    return (x >= 0 && x < BOARD_SIZE && y >= 0 && y < BOARD_SIZE && board[x][y] == -1);
}

bool solve_knight_tour(int board[BOARD_SIZE][BOARD_SIZE], int curr_x, int curr_y, int move_count, RenderCallback callback) {
    if (move_count == BOARD_SIZE * BOARD_SIZE) {
        return true;
    }

    for (int i = 0; i < 8; i++) {
        int next_x = curr_x + dx[i];
        int next_y = curr_y + dy[i];

        if (is_valid_move(board, next_x, next_y)) {
            board[next_x][next_y] = move_count;

            // visualization call
            if (callback != NULL) callback(board);

            if (solve_knight_tour(board, next_x, next_y, move_count + 1, callback)) {
                return true;
            }

            // BACKTRACKING
            board[next_x][next_y] = -1;
            
            if (callback != NULL) callback(board);
        }
    }
    return false;
}