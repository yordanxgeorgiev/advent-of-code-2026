#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int ROWS = 140;
int COLS = 140;

typedef struct
{
    int i;
    int j;

    int option;
} Position;

void print(char matrix[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            printf("%c", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

long long calculate_score(char matrix[ROWS][COLS])
{
    long long score = 0;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            int k = 0;
            switch (matrix[i][j])
            {
            case '|':
                k = 2;
                break;
            case '-':
                k = 3;
                break;
            case 'F':
                k = 5;
                break;
            case '7':
                k = 7;
                break;
            case 'L':
                k = 11;
                break;
            case 'J':
                k = 13;
                break;
            }
            if (k != 0)
                score += k * (1 + i + j * 1000);
        }
    }
    return score;
}

bool must_connect_top(char matrix[ROWS][COLS], int i, int j)
{
    if (i < 1)
        return false;

    char c = matrix[i - 1][j];
    if (c != '.' && c != '|' && c != 'F' && c != '7')
        return false;

    return true;
}

bool must_connect_bot(char matrix[ROWS][COLS], int i, int j)
{
    if (i >= ROWS - 1)
        return false;

    char c = matrix[i + 1][j];
    if (c != '.' && c != '|' && c != 'J' && c != 'L')
        return false;

    return true;
}

bool must_connect_left(char matrix[ROWS][COLS], int i, int j)
{
    if (j < 1)
        return false;

    char c = matrix[i][j - 1];
    if (c != '.' && c != '-' && c != 'F' && c != 'L')
        return false;

    return true;
}

bool must_connect_right(char matrix[ROWS][COLS], int i, int j)
{
    if (j >= COLS - 1)
        return false;

    char c = matrix[i][j + 1];
    if (c != '.' && c != '-' && c != 'J' && c != '7')
        return false;

    return true;
}

bool cant_connect_top(char matrix[ROWS][COLS], int i, int j)
{
    if (i < 1)
        return true;

    char c = matrix[i - 1][j];
    if (c == '|' || c == 'F' || c == '7')
        return false;

    return true;
}

bool cant_connect_bot(char matrix[ROWS][COLS], int i, int j)
{
    if (i >= ROWS - 1)
        return true;

    char c = matrix[i + 1][j];
    if (c == '|' || c == 'J' || c == 'L')
        return false;

    return true;
}

bool cant_connect_left(char matrix[ROWS][COLS], int i, int j)
{
    if (j < 1)
        return true;

    char c = matrix[i][j - 1];
    if (c == '-' || c == 'F' || c == 'L')
        return false;

    return true;
}

bool cant_connect_right(char matrix[ROWS][COLS], int i, int j)
{
    if (j >= COLS - 1)
        return true;

    char c = matrix[i][j + 1];
    if (c == '-' || c == 'J' || c == '7')
        return false;

    return true;
}

bool check_position(char matrix[ROWS][COLS], int i, int j, char a)
{
    switch (a)
    {
    case '-':
        return (
            must_connect_left(matrix, i, j) &&
            must_connect_right(matrix, i, j) &&
            cant_connect_top(matrix, i, j) &&
            cant_connect_bot(matrix, i, j));
    case '|':
        return (
            must_connect_top(matrix, i, j) &&
            must_connect_bot(matrix, i, j) &&
            cant_connect_left(matrix, i, j) &&
            cant_connect_right(matrix, i, j));
    case 'L':
        return (
            must_connect_top(matrix, i, j) &&
            must_connect_right(matrix, i, j) &&
            cant_connect_left(matrix, i, j) &&
            cant_connect_bot(matrix, i, j));
    case 'J':
        return (
            must_connect_left(matrix, i, j) &&
            must_connect_top(matrix, i, j) &&
            cant_connect_right(matrix, i, j) &&
            cant_connect_bot(matrix, i, j));
    case '7':
        return (
            must_connect_left(matrix, i, j) &&
            must_connect_bot(matrix, i, j) &&
            cant_connect_top(matrix, i, j) &&
            cant_connect_right(matrix, i, j));
    case 'F':
        return (
            must_connect_bot(matrix, i, j) &&
            must_connect_right(matrix, i, j) &&
            cant_connect_top(matrix, i, j) &&
            cant_connect_left(matrix, i, j));
    }

    return true;
}

int find_loop(char matrix[ROWS][COLS])
{
    bool visited[ROWS][COLS];
    memset(visited, 0, sizeof(visited));

    int i = 1, j = 0;
    int prev_i = 0, prev_j = 0;
    visited[0][0] = true;
    int path = 0;

    while (!visited[i][j])
    {
        path++;
        visited[i][j] = true;
        char c = matrix[i][j];
        if (c == '.')
        {
            return 0;
        }
        switch (c)
        {
        case '-':
            if (j == prev_j + 1)
                prev_j = j++;
            else
                prev_j = j--;
            break;
        case '|':
            if (i == prev_i + 1)
                prev_i = i++;
            else
                prev_i = i--;
            break;
        case 'L':
            if (i == prev_i + 1)
            {
                prev_i = i;
                j++;
            }
            else
            {
                prev_j = j;
                i--;
            }
            break;
        case 'J':
            if (i == prev_i + 1)
            {
                prev_i = i;
                j--;
            }
            else
            {
                prev_j = j;
                i--;
            }
            break;
        case '7':
            if (i == prev_i - 1)
            {
                prev_i = i;
                j--;
            }
            else
            {
                prev_j = j;
                i++;
            }
            break;
        case 'F':
            if (i == prev_i - 1)
            {
                prev_i = i;
                j++;
            }
            else
            {
                prev_j = j;
                i++;
            }
            break;
        }
    }
    return path;
}

int main()
{
    FILE *file = fopen("../input_2.txt", "r");
    char line[COLS + 3];
    char matrix[ROWS][COLS];

    int i = 0;
    while (fgets(line, COLS + 3, file) != NULL)
    {
        line[COLS] = '\0';
        memcpy(matrix[i], line, COLS);
        i++;
    }

    // find open positions
    Position positions[2000] = {0};
    int positions_length = 0;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (matrix[i][j] == '.')
            {
                positions[positions_length].i = i;
                positions[positions_length].j = j;
                positions_length++;
            }
        }
    }

    // bruteforce with backtracking
    i = 0;
    int path = 0;
    int max_path = 0;

    while (i >= 0)
    {
        if (i >= positions_length)
        {
            path = find_loop(matrix);
            if (path > 19025)
                break;
            i--;
        }

        Position *p = &positions[i];
        p->option++;

        if (p->option > 6)
        {
            p->option = 0;
            matrix[p->i][p->j] = '.';
            i--;
            continue;
        }

        char c;
        switch (p->option)
        {
        case 1:
            c = '-';
            break;
        case 2:
            c = '|';
            break;
        case 3:
            c = 'L';
            break;
        case 4:
            c = 'J';
            break;
        case 5:
            c = '7';
            break;
        case 6:
            c = 'F';
            break;
        }

        matrix[p->i][p->j] = c;
        bool valid = check_position(matrix, p->i, p->j, c);
        if (valid)
        {
            path = find_loop(matrix);
            if (path > 0 && path < 19025)
            {
                if(path > max_path)
                {
                    max_path = path;
                    printf("%d\n", path);
                }
                continue;
            }
            else
            {
                i++;
            }
        }
        else
        {
            continue;
        }
    }

    print(matrix);
    printf("%d\n", path);
    long long score = calculate_score(matrix);
    printf("%lld\n", score);

    return 0;
}