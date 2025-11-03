#ifndef GRID_H
#define GRID_H

#define MAX 20   // grid size

// cell states
#define EMPTY 0
#define OBSTACLE 1
#define START 2
#define END 3
#define PATH 4
#define VISITED 5

void init_grid(int grid[MAX][MAX]);
void generate_obstacles(int grid[MAX][MAX], int count);
void display_grid(int grid[MAX][MAX]);
void set_start_end(int grid[MAX][MAX], int *sx, int *sy, int *ex, int *ey);

#endif

