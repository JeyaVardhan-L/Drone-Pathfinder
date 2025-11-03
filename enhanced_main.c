#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#include "grid.h"
#include "astar.h"

#define MAX_DRONES 6
#define STEP_DELAY_US 120000

// draw using ANSI colors; overlay drones (numbered)
void draw_enhanced(int base_grid[MAX][MAX], int drone_x[], int drone_y[], int drone_active[], int drones) {
    // color codes
    const char *reset = "\033[0m";
    const char *bg_empty = "\033[47m"; // white background
    const char *bg_obst  = "\033[40m"; // black
    const char *bg_start = "\033[42m"; // green
    const char *bg_end   = "\033[41m"; // red
    const char *bg_path  = "\033[44m"; // blue
    const char *bg_vis   = "\033[43m"; // yellow

    system("clear");
    for (int i = 0; i < MAX; ++i) {
        for (int j = 0; j < MAX; ++j) {
            int printed = 0;
            // is a drone here?
            for (int d=0; d<drones; ++d) {
                if (drone_active[d] && drone_x[d] == i && drone_y[d] == j) {
                    // print drone id on colored bg
                    int id = (d % 9) + 1;
                    printf("\033[46m %d %s", id, reset); // cyan bg
                    printed = 1;
                    break;
                }
            }
            if (printed) continue;

            int cell = base_grid[i][j];
            switch (cell) {
                case EMPTY:  printf("%s   %s", bg_empty, reset); break;
                case OBSTACLE:printf("%s   %s", bg_obst, reset); break;
                case START:  printf("%s S %s", bg_start, reset); break;
                case END:    printf("%s E %s", bg_end, reset); break;
                case PATH:   printf("%s   %s", bg_path, reset); break;
                case VISITED:printf("%s . %s", bg_vis, reset); break;
                default:     printf("%s   %s", bg_empty, reset); break;
            }
        }
        printf("\n");
    }
}

// helper to copy grid
void copy_grid(int src[MAX][MAX], int dst[MAX][MAX]) {
    memcpy(dst, src, sizeof(int)*MAX*MAX);
}

// Run single-vehicle A* and animate result
void demo_single_astar(int base_grid[MAX][MAX]) {
    int sx, sy, ex, ey;
    printf("Enter Start (row col): "); scanf("%d %d", &sx, &sy);
    printf("Enter End   (row col): "); scanf("%d %d", &ex, &ey);

    int grid_copy[MAX][MAX];
    copy_grid(base_grid, grid_copy);
    grid_copy[sx][sy] = START;
    grid_copy[ex][ey] = END;

    AStarResult r = run_astar(grid_copy, sx, sy, ex, ey);
    if (r.path == NULL) {
        printf("No path found by A*.\n");
        return;
    }

    // animate overlay path one step at a time
    int drone_x = sx, drone_y = sy;
    for (int i=0;i<r.length;i++) {
        // draw base + path up to i
        int show_grid[MAX][MAX];
        copy_grid(base_grid, show_grid);
        for (int k=0;k<r.length && k<=i;k++) {
            int px = r.path[k].x, py = r.path[k].y;
            if (!(px==sx && py==sy) && !(px==ex && py==ey))
                show_grid[px][py] = PATH;
        }
        // overlay drone current pos = r.path[i]
        int dx = r.path[i].x, dy = r.path[i].y;
        int drone_x_arr[1] = {dx}, drone_y_arr[1] = {dy}, active[1] = {1};
        draw_enhanced(show_grid, drone_x_arr, drone_y_arr, active, 1);
        usleep(STEP_DELAY_US);
    }

    printf("\nA* finished: nodes visited=%d, path length=%d, time=%.6f sec\n",
           r.nodes_visited, r.length, r.elapsed_sec);
    astar_free(&r);
}

// Multi-drone demo: user supplies up to MAX_DRONES start/end pairs, A* each, then animate all moving step-by-step
void demo_multi_drone(int base_grid[MAX][MAX]) {
    int drones;
    printf("How many drones (1-%d)? ", MAX_DRONES); scanf("%d", &drones);
    if (drones < 1) drones = 1;
    if (drones > MAX_DRONES) drones = MAX_DRONES;

    // arrays to hold computed paths
    AStarResult results[MAX_DRONES];
    for (int i=0;i<drones;i++) results[i].path = NULL;

    for (int i=0;i<drones;i++) {
        int sx, sy, ex, ey;
        printf("Drone %d Start (row col): ", i+1); scanf("%d %d", &sx, &sy);
        printf("Drone %d End   (row col): ", i+1); scanf("%d %d", &ex, &ey);
        int grid_copy[MAX][MAX];
        copy_grid(base_grid, grid_copy);
        grid_copy[sx][sy] = START;
        grid_copy[ex][ey] = END;
        results[i] = run_astar(grid_copy, sx, sy, ex, ey);
        if (results[i].path == NULL) {
            printf("Drone %d: No path found. It will stay idle.\n", i+1);
        } else {
            printf("Drone %d: path length=%d nodes_visited=%d time=%.6f sec\n",
                   i+1, results[i].length, results[i].nodes_visited, results[i].elapsed_sec);
        }
    }

    // find max length to know how many steps to animate
    int maxlen = 0;
    for (int i=0;i<drones;i++) if (results[i].path && results[i].length > maxlen) maxlen = results[i].length;

    // animate: at step t, drone position is path[min(t, length-1)]
    for (int t=0;t<maxlen;t++) {
        int drone_x[MAX_DRONES], drone_y[MAX_DRONES], active[MAX_DRONES];
        for (int d=0; d<drones; d++) {
            if (results[d].path == NULL) { active[d]=0; drone_x[d]=drone_y[d]=-1; continue; }
            int idx = t;
            if (idx >= results[d].length) idx = results[d].length - 1;
            drone_x[d] = results[d].path[idx].x;
            drone_y[d] = results[d].path[idx].y;
            active[d] = 1;
        }

        draw_enhanced((int (*)[MAX])base_grid, drone_x, drone_y, active, drones);
        usleep(STEP_DELAY_US);
    }

    // final summary
    printf("\nMulti-drone run complete. Summary:\n");
    for (int i=0;i<drones;i++) {
        if (results[i].path)
            printf("Drone %d: length=%d nodes=%d time=%.6f\n", i+1, results[i].length, results[i].nodes_visited, results[i].elapsed_sec);
        else
            printf("Drone %d: no path\n", i+1);
    }

    // free
    for (int i=0;i<drones;i++) astar_free(&results[i]);
}

int main() {
    int base_grid[MAX][MAX];
    init_grid(base_grid);
    int obstacles = MAX * MAX / 4; // denser obstacles by default
    generate_obstacles(base_grid, obstacles);

    while (1) {
        printf("\n=== Enhanced Drone Simulator (A* + Multi-Drone + Stats) ===\n");
        printf("1. Show Base Grid\n");
        printf("2. Single Drone A* (animated)\n");
        printf("3. Multi-Drone Mode (animated)\n");
        printf("4. Regenerate Obstacles\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        int ch; scanf("%d", &ch);
        if (ch == 1) {
            // draw overlay with no drones
            int dx[1] = {-1}, dy[1] = {-1}, active[1] = {0};
            draw_enhanced(base_grid, dx, dy, active, 0);
        } else if (ch == 2) {
            demo_single_astar(base_grid);
        } else if (ch == 3) {
            demo_multi_drone(base_grid);
        } else if (ch == 4) {
            init_grid(base_grid);
            generate_obstacles(base_grid, obstacles);
            printf("Obstacles regenerated.\n");
        } else if (ch == 5) {
            break;
        } else {
            printf("Invalid option.\n");
        }
    }

    return 0;
}

