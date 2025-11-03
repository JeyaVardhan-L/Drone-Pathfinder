#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include "astar.h"
#include "heap.h"

// 4-neighbor moves
static int dx[4] = {-1, 1, 0, 0};
static int dy[4] = {0, 0, -1, 1};

// Manhattan heuristic
static inline double heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

AStarResult run_astar(int base_grid[MAX][MAX], int sx, int sy, int ex, int ey) {
    AStarResult res;
    res.path = NULL;
    res.length = 0;
    res.nodes_visited = 0;
    res.elapsed_sec = 0.0;

    int grid[MAX][MAX];
    // copy base grid so we don't mutate original
    memcpy(grid, base_grid, sizeof(grid));

    int closed[MAX][MAX] = {0};
    double gscore[MAX][MAX];
    for (int i=0;i<MAX;i++) for (int j=0;j<MAX;j++) gscore[i][j] = 1e18;
    Point parent[MAX][MAX];

    MinHeap *open = heap_create(MAX*MAX/2 + 16);
    clock_t t0 = clock();

    gscore[sx][sy] = 0;
    double f0 = heuristic(sx, sy, ex, ey);
    heap_push(open, sx, sy, f0);

    int found = 0;
    while (!heap_empty(open)) {
        HeapNode cur = heap_pop(open);
        int cx = cur.x, cy = cur.y;

        if (closed[cx][cy]) continue;
        closed[cx][cy] = 1;
        res.nodes_visited++;

        if (cx == ex && cy == ey) { found = 1; break; }

        for (int k=0;k<4;k++) {
            int nx = cx + dx[k], ny = cy + dy[k];
            if (nx < 0 || ny < 0 || nx >= MAX || ny >= MAX) continue;
            if (grid[nx][ny] == OBSTACLE) continue;
            if (closed[nx][ny]) continue;

            double tentative_g = gscore[cx][cy] + 1.0;
            if (tentative_g < gscore[nx][ny]) {
                gscore[nx][ny] = tentative_g;
                parent[nx][ny] = (Point){cx, cy};
                double f = tentative_g + heuristic(nx, ny, ex, ey);
                heap_push(open, nx, ny, f);
            }
        }
    }

    clock_t t1 = clock();
    res.elapsed_sec = (double)(t1 - t0) / CLOCKS_PER_SEC;

    if (!found) {
        heap_free(open);
        res.length = 0;
        res.path = NULL;
        return res;
    }

    // reconstruct path
    // count length first
    int lx = ex, ly = ey;
    int count = 0;
    while (!(lx == sx && ly == sy)) {
        count++;
        Point p = parent[lx][ly];
        lx = p.x; ly = p.y;
    }
    // allocate path (including start)
    res.path = malloc(sizeof(Point) * (count + 1));
    res.length = count + 1;
    // fill from end to start
    lx = ex; ly = ey;
    for (int i = res.length - 1; i >= 0; --i) {
        res.path[i].x = lx;
        res.path[i].y = ly;
        if (lx == sx && ly == sy) break;
        Point p = parent[lx][ly];
        lx = p.x; ly = p.y;
    }

    heap_free(open);
    return res;
}

void astar_free(AStarResult *res) {
    if (!res) return;
    free(res->path);
    res->path = NULL;
    res->length = 0;
}

