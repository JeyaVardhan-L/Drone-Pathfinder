#ifndef PATHFINDING_H
#define PATHFINDING_H

#include "grid.h"

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point points[MAX*MAX];
    int front, rear;
} Queue;

void bfs_pathfind(int grid[MAX][MAX], int sx, int sy, int ex, int ey);

#endif

