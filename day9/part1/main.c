#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int ROWS = 140;
int COLS = 140;

typedef struct
{
    int i;
    int j;
    char value;

    bool connects[4];
    bool can_connect[4];
} Vertex;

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

void update_neighbours(Vertex vertices[ROWS][COLS], int i, int j)
{
    switch (vertices[i][j].value)
    {
    case '.':
        break;
    case '#':
        if (i > 0)
            vertices[i - 1][j].can_connect[2] = false;
        if (j > 0)
            vertices[i][j - 1].can_connect[1] = false;
        if (i < ROWS - 1)
            vertices[i + 1][j].can_connect[0] = false;
        if (j < COLS - 1)
            vertices[i][j + 1].can_connect[3] = false;
        break;
    case 'F':
        if (i > 0)
            vertices[i - 1][j].can_connect[2] = false;
        if (j > 0)
            vertices[i][j - 1].can_connect[1] = false;
        if (i < ROWS - 1)
            vertices[i + 1][j].connects[0] = true;
        if (j < COLS - 1)
            vertices[i][j + 1].connects[3] = true;
        break;
    case '7':
        if (i > 0)
            vertices[i - 1][j].can_connect[2] = false;
        if (j > 0)
            vertices[i][j - 1].connects[1] = true;
        if (i < ROWS - 1)
            vertices[i + 1][j].connects[0] = true;
        if (j < COLS - 1)
            vertices[i][j + 1].can_connect[3] = false;
        break;
    case 'L':
        if (i > 0)
            vertices[i - 1][j].connects[2] = true;
        if (j > 0)
            vertices[i][j - 1].can_connect[1] = false;
        if (i < ROWS - 1)
            vertices[i + 1][j].can_connect[0] = false;
        if (j < COLS - 1)
            vertices[i][j + 1].connects[3] = true;
        break;
    case 'J':
        if (i > 0)
            vertices[i - 1][j].connects[2] = true;
        if (j > 0)
            vertices[i][j - 1].connects[1] = true;
        if (i < ROWS - 1)
            vertices[i + 1][j].can_connect[0] = false;
        if (j < COLS - 1)
            vertices[i][j + 1].can_connect[3] = false;
        break;
    case '|':
        if (i > 0)
            vertices[i - 1][j].connects[2] = true;
        if (j > 0)
            vertices[i][j - 1].can_connect[1] = false;
        if (i < ROWS - 1)
            vertices[i + 1][j].connects[0] = true;
        if (j < COLS - 1)
            vertices[i][j + 1].can_connect[3] = false;
        break;
    case '-':
        if (i > 0)
            vertices[i - 1][j].can_connect[2] = false;
        if (j > 0)
            vertices[i][j - 1].connects[1] = true;
        if (i < ROWS - 1)
            vertices[i + 1][j].can_connect[0] = false;
        if (j < COLS - 1)
            vertices[i][j + 1].connects[3] = true;
        break;
    }
}

char solve(Vertex *v)
{
    if (v->value != '.')
        return v->value;

    int can_connect = 0;
    int connected = 0;
    for (int i = 0; i < 4; i++)
    {
        can_connect += v->can_connect[i];
        connected += v->connects[i];
    }

    int a = -1, b = -1;

    if (connected == 2)
    {
        for (int j = 0; j < 4; j++)
        {
            if (v->connects[j])
            {
                if (a == -1)
                    a = j;
                else
                    b = j;
            }
        }
    }
    else if (can_connect == 2 && connected == 0)
    {
        for (int j = 0; j < 4; j++)
        {
            if (v->can_connect[j])
            {
                if (a == -1)
                    a = j;
                else
                    b = j;
            }
        }
    }
    else if (connected == 1 && can_connect <= 2)
    {
        for (int j = 0; j < 4; j++)
        {
            if (v->connects[j])
            {
                if (a == -1)
                    a = j;
                else
                    b = j;
            }
        }
        for (int j = 0; j < 4; j++)
        {
            if (v->can_connect[j] && a != j)
                b = j;
        }
    }

    if (a == -1 || b == -1)
        return v->value;

    if (a > b)
    {
        int tmp = a;
        a = b;
        b = tmp;
    }

    if (a == 0 && b == 1)
        v->value = 'L';
    else if (a == 1 && b == 2)
        v->value = 'F';
    else if (a == 2 && b == 3)
        v->value = '7';
    else if (a == 0 && b == 3)
        v->value = 'J';
    else if (a == 0 && b == 2)
        v->value = '|';
    else if (a == 1 && b == 3)
        v->value = '-';
    v->connects[a] = true;
    v->connects[b] = true;

    for (int i = 0; i < 4; i++)
    {
        if (i != a && i != b)
            v->can_connect[i] = false;
    }

    return v->value;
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

int main()
{
    FILE *file = fopen("../input.txt", "r");
    char line[COLS + 3];
    static char matrix[140][140];
    static Vertex vertices[140][140];
    memset(vertices, 0, sizeof(Vertex) * ROWS * COLS);

    int i = 0;
    while (fgets(line, COLS + 3, file) != NULL)
    {
        line[COLS] = '\0';
        memcpy(matrix[i], line, COLS);

        for (int j = 0; j < COLS; j++)
        {
            Vertex *v = &vertices[i][j];
            v->i = i;
            v->j = j;
            v->value = matrix[i][j];

            switch (matrix[i][j])
            {
            case '.':
                v->can_connect[0] = true;
                v->can_connect[1] = true;
                v->can_connect[2] = true;
                v->can_connect[3] = true;
                break;
            case 'F':
                v->can_connect[1] = true;
                v->can_connect[2] = true;
                v->connects[1] = true;
                v->connects[2] = true;
                break;
            case '7':
                v->can_connect[2] = true;
                v->can_connect[3] = true;
                v->connects[2] = true;
                v->connects[3] = true;
                break;
            case 'L':
                v->can_connect[0] = true;
                v->can_connect[1] = true;
                v->connects[0] = true;
                v->connects[1] = true;
                break;
            case 'J':
                v->can_connect[0] = true;
                v->can_connect[3] = true;
                v->connects[0] = true;
                v->connects[3] = true;
                break;
            case '|':
                v->can_connect[0] = true;
                v->can_connect[2] = true;
                v->connects[0] = true;
                v->connects[2] = true;
                break;
            case '-':
                v->can_connect[1] = true;
                v->can_connect[3] = true;
                v->connects[1] = true;
                v->connects[3] = true;
                break;
            }
            if (i == 3 && j == 3)
            {
                int x = 4;
            }
        }
        i++;
    }

    for (int i = 0; i < COLS; i++)
    {
        vertices[0][i].can_connect[0] = false;
        vertices[ROWS - 1][i].can_connect[2] = false;
    }

    for (int i = 0; i < ROWS; i++)
    {
        vertices[i][0].can_connect[3] = false;
        vertices[i][COLS - 1].can_connect[1] = false;
    }

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            update_neighbours(vertices, i, j);
        }
    }

    // print(matrix);
    int solved = 1;
    while (solved > 0)
    {
        solved = 0;

        for (int i = 0; i < ROWS; i++)
        {
            for (int j = 0; j < COLS; j++)
            {
                char s1 = vertices[i][j].value;
                char s2 = solve(&vertices[i][j]);
                if (s1 != s2)
                {
                    matrix[i][j] = s2;
                    update_neighbours(vertices, i, j);
                    solved++;
                }
            }
        }
    }

    print(matrix);
    long long score = calculate_score(matrix);
    printf("%lld\n", score);

    return 0;
}