#include <SDL2/SDL.h>
#include <stdio.h>
#include "knight.h"

const int SCREEN_SIZE = 600;
const int TILE_SIZE = SCREEN_SIZE / BOARD_SIZE;

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;

// drawing one frame
void sdl_visualizer(int board[BOARD_SIZE][BOARD_SIZE]) {
    SDL_Event event;
    // anti-freeze
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            SDL_DestroyRenderer(renderer);
            SDL_DestroyWindow(window);
            SDL_Quit();
            exit(0);
        }
    }

    // clean
    SDL_SetRenderDrawColor(renderer, 44, 44, 44, 255); 
    SDL_RenderClear(renderer);

    // 2. Малювання дошки та ходів
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            SDL_Rect tile = { i * TILE_SIZE, j * TILE_SIZE, TILE_SIZE, TILE_SIZE };

            // color
            if ((i + j) % 2 == 0) SDL_SetRenderDrawColor(renderer, 60, 60, 60, 255);
            else SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
            SDL_RenderFillRect(renderer, &tile);

            // check for visited
            if (board[i][j] != -1) {
                int intensity = (board[i][j] * 255) / (BOARD_SIZE * BOARD_SIZE);
                SDL_SetRenderDrawColor(renderer, 0, intensity, 255 - intensity, 200);
                
                SDL_Rect fill = { i * TILE_SIZE + 5, j * TILE_SIZE + 5, TILE_SIZE - 10, TILE_SIZE - 10 };
                SDL_RenderFillRect(renderer, &fill);
            }
        }
    }

    // drawing lines
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 150);
    for (int move = 0; move < BOARD_SIZE * BOARD_SIZE - 1; move++) {
        int x1 = -1, y1 = -1, x2 = -1, y2 = -1;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (board[i][j] == move) { x1 = i; y1 = j; }
                if (board[i][j] == move + 1) { x2 = i; y2 = j; }
            }
        }
        if (x1 != -1 && x2 != -1) {
            SDL_RenderDrawLine(renderer, 
                x1 * TILE_SIZE + TILE_SIZE/2, y1 * TILE_SIZE + TILE_SIZE/2,
                x2 * TILE_SIZE + TILE_SIZE/2, y2 * TILE_SIZE + TILE_SIZE/2);
        }
    }

    SDL_RenderPresent(renderer);
    SDL_Delay(0.5); // anim speed
}

int main(int argc, char* argv[]) {
    // SDL init
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("Backtracking: Knight's Tour", 
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
        SCREEN_SIZE, SCREEN_SIZE, SDL_WINDOW_SHOWN);
    
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    int board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);

    // starting pos
    board[0][0] = 0;

    // algorithm start
    if (solve_knight_tour(board, 0, 0, 1, sdl_visualizer)) {
        printf("Solved!\n");
        // anti-closing
        SDL_Event e;
        bool quit = false;
        while (!quit) {
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_QUIT) quit = true;
            }
        }
    } else {
        printf("Route doesnt exist.\n");
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}