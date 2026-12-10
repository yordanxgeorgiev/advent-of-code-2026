#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 50
#define MAX_COLS 100
#define MAX_BFS_Q_LENGTH 100

typedef struct
{
    int rows;
    int cols;

    char data[MAX_ROWS][MAX_COLS];
} Grid;

void print_grid(Grid *grid)
{
    for (int i = 0; i < grid->rows; i++)
    {
        for (int j = 0; j < grid->cols; j++)
        {
            printf("%c", grid->data[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void read_grids(Grid grids[10], int *grids_length)
{
    FILE *file = fopen("../input.txt", "r");
    char line[1024];

    Grid *grid = &grids[0];

    while (fgets(line, 1024, file) != NULL)
    {
        if (line[0] == '\n')
        {
            grid = &grids[(*grids_length)++];
            continue;
        }

        if (grid->cols == 0)
        {
            grid->cols = strlen(line) - 1;
        }
        line[grid->cols] = '\0';
        strcpy(grid->data[grid->rows], line);
        grid->rows++;
    }
}

int bfs(Grid *grid, int s_i, int s_j)
{
    int queue[MAX_BFS_Q_LENGTH][2];
    memset(queue, 0, sizeof(queue));

    queue[0][0] = s_i;
    queue[0][1] = s_j;
    int length = 1;
    int front = 0;
    int back = 1;
    int level = 0;

    int transformations[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    while (length > 0)
    {
        level++;
        int level_length = length;

        for (int i = 0; i < level_length; i++)
        {
            int pos[2];
            memcpy(pos, queue[front], sizeof(pos));
            if (grid->data[pos[0]][pos[1]] != '@')
                grid->data[pos[0]][pos[1]] = '!';

            for (int j = 0; j < 4; j++)
            {
                int t[2];
                memcpy(t, transformations[j], sizeof(t));
                int new_x = pos[0] + t[0];
                int new_y = pos[1] + t[1];

                if (new_x > 0 && new_x < grid->rows && new_y > 0 && new_y < grid->cols && (grid->data[new_x][new_y] == '.' || grid->data[new_x][new_y] == 'S'))
                {
                    if (grid->data[new_x][new_y] == 'S')
                    {
                        return level;
                    }
                    queue[back][0] = new_x;
                    queue[back][1] = new_y;
                    back++;
                    length++;
                    if (back >= MAX_BFS_Q_LENGTH)
                        back = 0;
                    if (front == back)
                    {
                        perror("snake eats its tail");
                        exit(1);
                    }
                }
            }

            front++;
            length--;
            if (front >= MAX_BFS_Q_LENGTH)
                front = 0;
        }
    }
}

int main()
{
    Grid grids[10] = {0};
    int grids_length = 1;
    read_grids(grids, &grids_length);

    long long result = 1;

    for (int grid_idx = 0; grid_idx < grids_length; grid_idx++)
    {
        long long local_result = 0;

        for (int i = 0; i < grids[grid_idx].rows; i++)
        {
            for (int j = 0; j < grids[grid_idx].cols; j++)
            {
                if (grids[grid_idx].data[i][j] == '@')
                {
                    local_result += bfs(&grids[grid_idx], i, j);
                }
            }
        }

        result *= local_result;
    }

    printf("%lld\n", result);
    return 0;
}