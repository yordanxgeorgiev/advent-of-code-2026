#include <stdio.h>
#include <string.h>

#define ROWS 141
#define COLS 141

int main()
{
    char grid[ROWS][COLS];
    FILE *file = fopen("../input.txt", "r");

    char row[COLS + 3];
    for (int i = 0; i < ROWS; i++)
    {
        fgets(row, sizeof(row), file);
        memcpy(grid[i], row, COLS);
    }

    long long squares = 0;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (grid[i][j] != '#')
                continue;

            for (int k = 1; (i + k < ROWS) && (j + k < COLS); k++)
            {
                if (
                    (grid[i + k][j + k] == '#')
                    && (grid[i + k][j] == '#')
                    && (grid[i][j + k] == '#')
                )
                    squares++;
            }
        }
    }

    printf("%lld", squares);
    return 0;
}