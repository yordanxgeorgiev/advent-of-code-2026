
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

# define segment_size 26

enum
{
    ROWS = 140,
    COLS = 140
};

enum
{
    UP,
    RIGHT,
    DOWN,
    LEFT,
    DIRECTIONS
};

typedef struct
{
    char value;
    bool connections[DIRECTIONS];
} Pipe;

const int DR[] = {-1, 0, 1, 0};
const int DC[] = {0, 1, 0, -1};

const int OPPOSITE[] = {DOWN, LEFT, UP, RIGHT};

const char PIPE_TYPES[] = {'-', '|', 'L', 'J', '7', 'F'};

const Pipe PIPES[] = {
    {'-', {false, true, false, true}},
    {'|', {true, false, true, false}},
    {'L', {true, true, false, false}},
    {'J', {true, false, false, true}},
    {'7', {false, false, true, true}},
    {'F', {false, true, true, false}}};

bool connects(char pipe, int direction)
{
    for (int i = 0; i < 6; i++)
    {
        if (PIPES[i].value == pipe)
            return PIPES[i].connections[direction];
    }

    return false;
}

void print(char matrix[ROWS][COLS])
{
    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
            printf("%c", matrix[i][j]);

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

bool valid_segment_pipe(
    char matrix[ROWS][COLS],
    char segment[segment_size][segment_size],
    int si,
    int sj,
    int i,
    int j,
    char pipe)
{
    for (int d = 0; d < DIRECTIONS; d++)
    {
        int ni = si + i + DR[d];
        int nj = sj + j + DC[d];

        bool current = connects(pipe, d);

        if (ni < 0 || ni >= ROWS ||
            nj < 0 || nj >= COLS)
        {
            if (current)
                return false;

            continue;
        }

        int li = i + DR[d];
        int lj = j + DC[d];

        char neighbor;

        if (li >= 0 && li < segment_size &&
            lj >= 0 && lj < segment_size)
        {
            neighbor = segment[li][lj];
        }
        else
        {
            neighbor = matrix[ni][nj];
        }

        if (neighbor == '.')
            continue;

        bool neighbor_connects =
            connects(neighbor, OPPOSITE[d]);

        if (current != neighbor_connects)
            return false;
    }

    return true;
}

bool dfs_cycle(
    char segment[segment_size][segment_size],
    int i,
    int j,
    int pi,
    int pj,
    bool visited[segment_size][segment_size])
{
    visited[i][j] = true;

    for (int d = 0; d < DIRECTIONS; d++)
    {
        int ni = i + DR[d];
        int nj = j + DC[d];

        if (ni < 0 || ni >= segment_size ||
            nj < 0 || nj >= segment_size)
            continue;

        if (segment[ni][nj] == '.')
            continue;

        if (!connects(segment[i][j], d))
            continue;

        if (!connects(segment[ni][nj], OPPOSITE[d]))
            continue;

        if (ni == pi && nj == pj)
            continue;

        if (visited[ni][nj])
            return true;

        if (dfs_cycle(
                segment, ni, nj,
                i, j, visited))
            return true;
    }

    return false;
}

bool has_cycle(char segment[segment_size][segment_size])
{
    bool visited[segment_size][segment_size] = {false};

    for (int i = 0; i < segment_size; i++)
    {
        for (int j = 0; j < segment_size; j++)
        {
            if (segment[i][j] == '.' ||
                visited[i][j])
                continue;

            if (dfs_cycle(
                    segment, i, j,
                    -1, -1, visited))
                return true;
        }
    }

    return false;
}

bool solve_segment(
    char matrix[ROWS][COLS],
    char segment[segment_size][segment_size],
    int si,
    int sj)
{
    bool changed;

    do
    {
        changed = false;

        for (int i = 0; i < segment_size; i++)
        {
            for (int j = 0; j < segment_size; j++)
            {
                if (segment[i][j] != '.')
                {
                    if (!valid_segment_pipe(
                            matrix, segment,
                            si, sj, i, j,
                            segment[i][j]))
                        return false;

                    continue;
                }

                int matches = 0;
                char result = '.';

                for (int k = 0; k < 6; k++)
                {
                    char candidate = PIPE_TYPES[k];

                    if (valid_segment_pipe(
                            matrix, segment,
                            si, sj, i, j,
                            candidate))
                    {
                        matches++;
                        result = candidate;
                    }
                }

                if (matches == 0)
                    return false;

                if (matches == 1)
                {
                    segment[i][j] = result;
                    changed = true;
                }
            }
        }

    } while (changed);

    return !has_cycle(segment);
}

void try_position(
    char matrix[ROWS][COLS],
    int p_i,
    int p_j)
{
    if (matrix[p_i][p_j] != '.')
        return;

    int si = p_i - (segment_size - 1) / 2;
    int sj = p_j - (segment_size - 1) / 2;

    if (si < 0)
        si = 0;

    if (sj < 0)
        sj = 0;

    if (si > ROWS - segment_size)
        si = ROWS - segment_size;

    if (sj > COLS - segment_size)
        sj = COLS - segment_size;

    char original[segment_size][segment_size];

    for (int i = 0; i < segment_size; i++)
    {
        for (int j = 0; j < segment_size; j++)
            original[i][j] = matrix[si + i][sj + j];
    }

    int valid_options = 0;
    char result = '.';

    for (int k = 0; k < 6; k++)
    {
        char segment[segment_size][segment_size];

        memcpy(segment, original, sizeof(segment));

        segment[p_i - si][p_j - sj] = PIPE_TYPES[k];

        if (!solve_segment(matrix, segment, si, sj))
            continue;

        valid_options++;
        result = PIPE_TYPES[k];
    }

    if (valid_options == 1)
    {
        matrix[p_i][p_j] = result;

        printf("Solved (%d, %d): %c\n",
               p_i, p_j, result);
    }
}

int main(void)
{
    FILE *file = fopen("../input_2.txt", "r");

    if (file == NULL)
    {
        perror("Could not open input file");
        return 1;
    }

    char line[COLS + 3];
    char matrix[ROWS][COLS];

    int i = 0;

    while (i < ROWS && fgets(line, sizeof(line), file) != NULL)
    {
        memcpy(matrix[i], line, COLS);
        i++;
    }

    fclose(file);

    // Find unresolved positions.
    int positions[2000][2];
    int positions_length = 0;

    for (int i = 0; i < ROWS; i++)
    {
        for (int j = 0; j < COLS; j++)
        {
            if (matrix[i][j] == '.')
            {
                positions[positions_length][0] = i;
                positions[positions_length][1] = j;
                positions_length++;
            }
        }
    }

    printf("Open positions: %d\n", positions_length);

    int solved;

    do
    {
        solved = 0;

        for (int p = 0; p < positions_length; p++)
        {
            int pi = positions[p][0];
            int pj = positions[p][1];

            if (matrix[pi][pj] != '.')
                continue;

            try_position(matrix, pi, pj);

            if (matrix[pi][pj] != '.')
                solved++;
        }

        printf("Solved in this pass: %d\n", solved);

    } while (solved > 0);

    print(matrix);

    long long score = calculate_score(matrix);

    printf("Score: %lld\n", score);

    return 0;
}
