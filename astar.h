#ifndef ASTAR_H
#define ASTAR_H

#include "grid.h" // uses MAX

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point *path;
    int length;
    int nodes_visited;
    double elapsed_sec;
} AStarResult;

// Run A* on a copied grid. Returns dynamically allocated path (caller frees).
AStarResult run_astar(int base_grid[MAX][MAX], int sx, int sy, int ex, int ey);

// Utility to free result.path
void astar_free(AStarResult *res);

#endif

