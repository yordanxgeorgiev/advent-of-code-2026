#include <stdio.h>
#include <string.h>

#define ROWS 5
#define COLS 5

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

            for (int k = 1; i + k < ROWS; k++)
            {
                for (int rotation = 0; rotation < k; rotation++)
                {
                    if (!(
                        (j + k - rotation - 1 >= 0) && (j + k - rotation - 1 < COLS)
                        && (i + k - rotation >= 0) && (i + k - rotation < ROWS)
                        && (i + rotation < ROWS) && (j - rotation >= 0)
                    ))
                        continue;
                    if (
                        (grid[i + k][j + k - rotation - 1] == '#')
                        && (grid[i + k - rotation][j - rotation] == '#')
                        && (grid[i + rotation][j + k - rotation] == '#')
                    )
                    squares++;
                }
            }
        }
    }

    printf("%lld", squares);
    return 0;
}