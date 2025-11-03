#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "grid.h"

void init_grid(int grid[MAX][MAX]) {
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            grid[i][j] = EMPTY;
}

void generate_obstacles(int grid[MAX][MAX], int count) {
    srand(time(0));
    for (int i = 0; i < count; i++) {
        int x = rand() % MAX;
        int y = rand() % MAX;
        if (grid[x][y] == EMPTY)
            grid[x][y] = OBSTACLE;
    }
}

void display_grid(int grid[MAX][MAX]) {
    system("clear");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            switch (grid[i][j]) {
                case EMPTY: printf("⬜ "); break;
                case OBSTACLE: printf("⬛ "); break;
                case START: printf("🟩 "); break;
                case END: printf("🟥 "); break;
                case PATH: printf("🟦 "); break;
                case VISITED: printf("🟨 "); break;
            }
        }
        printf("\n");
    }
}

void set_start_end(int grid[MAX][MAX], int *sx, int *sy, int *ex, int *ey) {
    printf("Enter Start (row col): ");
    scanf("%d %d", sx, sy);
    printf("Enter End (row col): ");
    scanf("%d %d", ex, ey);
    grid[*sx][*sy] = START;
    grid[*ex][*ey] = END;
}

