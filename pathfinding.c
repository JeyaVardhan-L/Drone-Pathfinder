#include <stdio.h>
#include <unistd.h>
#include "pathfinding.h"
#include "grid.h"

int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

void enqueue(Queue *q, Point p) {
    q->points[q->rear++] = p;
}

Point dequeue(Queue *q) {
    return q->points[q->front++];
}

int is_empty(Queue *q) {
    return q->front == q->rear;
}

void bfs_pathfind(int grid[MAX][MAX], int sx, int sy, int ex, int ey) {
    Queue q = {.front = 0, .rear = 0};
    Point parent[MAX][MAX];
    int visited[MAX][MAX] = {0};

    enqueue(&q, (Point){sx, sy});
    visited[sx][sy] = 1;

    int found = 0;

    while (!is_empty(&q)) {
        Point cur = dequeue(&q);

        if (cur.x == ex && cur.y == ey) {
            found = 1;
            break;
        }

        for (int i = 0; i < 4; i++) {
            int nx = cur.x + dx[i], ny = cur.y + dy[i];
            if (nx >= 0 && ny >= 0 && nx < MAX && ny < MAX &&
                !visited[nx][ny] && grid[nx][ny] != OBSTACLE) {

                visited[nx][ny] = 1;
                parent[nx][ny] = cur;
                enqueue(&q, (Point){nx, ny});
                if (grid[nx][ny] != END)
                    grid[nx][ny] = VISITED;

                display_grid(grid);
                usleep(100000); // animation delay
            }
        }
    }

    if (!found) {
        printf("\nNo path found!\n");
        return;
    }

    // Trace path back
    Point cur = {ex, ey};
    while (!(cur.x == sx && cur.y == sy)) {
        Point p = parent[cur.x][cur.y];
        if (grid[cur.x][cur.y] != END)
            grid[cur.x][cur.y] = PATH;
        cur = p;
        display_grid(grid);
        usleep(100000);
    }

    display_grid(grid);
    printf("\nPath found successfully!\n");
}

