#include <stdio.h>
#include <stdlib.h>
#include "grid.h"
#include "pathfinding.h"

int main() {
    int grid[MAX][MAX];
    int sx, sy, ex, ey;
    int choice;

    init_grid(grid);
    generate_obstacles(grid, 50); // number of random obstacles

    while (1) {
        printf("\n===== Drone Pathfinding Simulator =====\n");
        printf("1. Display Grid\n");
        printf("2. Set Start & End Points\n");
        printf("3. Run BFS Pathfinding\n");
        printf("4. Reset Grid\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: display_grid(grid); break;
            case 2: set_start_end(grid, &sx, &sy, &ex, &ey); break;
            case 3: bfs_pathfind(grid, sx, sy, ex, ey); break;
            case 4: init_grid(grid); generate_obstacles(grid, 50); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}

