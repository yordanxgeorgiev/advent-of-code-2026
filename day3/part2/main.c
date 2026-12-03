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

    // i - row index of top left corner of square
    // j - column index of top left corner of square
    // k - square size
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
                    // the *2 part is because when rotation increases, the top left and bottom right corners move 1 step in opposite direction
                    if(
                        (j - rotation < 0)
                        || (i + rotation >= ROWS)
                        || (j + k - 2*rotation < 0)
                        || (j + k - rotation >= COLS)
                    )
                        continue;
                    if (
                        (grid[i + k][j + k - 2*rotation] == '#')
                        && (grid[i + k - rotation][j - rotation] == '#')
                        && (grid[i + rotation][j + k - rotation] == '#')
                    )
                    {
                        // printf("squares: i: %d j: %d k: %d r:%d\n", i, j, k, rotation);
                        squares++;
                    }
                }
            }
        }
    }

    printf("squares: %lld\n", squares);
    return 0;
}