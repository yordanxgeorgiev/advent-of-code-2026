#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDS_LENGTH 1024

typedef struct
{
    char name[12];
    int operation;
    int x;
    int y;
    char ref_a[12];
    char ref_b[12];
} Rule;

char *ids[IDS_LENGTH];
int ids_length = 0;

int id(char *s)
{
    for (int i = 0; i < ids_length; i++)
    {
        if (strcmp(ids[i], s) == 0)
            return i;
    }

    if (ids_length >= IDS_LENGTH)
    {
        perror("id overflow");
        return -1;
    }

    ids[ids_length] = s;
    return ids_length++;
}

Rule *read_input(int *rules_length)
{
    FILE *file = fopen("../input.txt", "r");
    char line[1024];

    Rule *rules = calloc(1024, sizeof(Rule));
    *rules_length = 0;

    while (fgets(line, 1024, file) != NULL)
    {
        Rule *rule = &rules[(*rules_length)++];

        if (sscanf(line, "%s is at %d,%d", rule->name, &rule->x, &rule->y) == 3)
        {
            rule->operation = 0;
            id(rule->name);
        }
        else if (sscanf(line, "%s is %d,%d from %s", rule->name, &rule->x, &rule->y, rule->ref_a) == 4)
        {
            rule->operation = 1;
            id(rule->name);
            id(rule->ref_a);
        }
        else if (sscanf(line, "%s is between %s and %s", rule->name, rule->ref_a, rule->ref_b) == 3)
        {
            rule->operation = 2;
            id(rule->name);
            id(rule->ref_a);
            id(rule->ref_b);
        }
    }

    fclose(file);
    return rules;
}

void swap_rows(double *matrix, int i, int j)
{
    for (int k = 0; k < ids_length + 2; k++)
    {
        double tmp = matrix[i * (ids_length + 2) + k];
        matrix[i * (ids_length + 2) + k] = matrix[j * (ids_length + 2) + k];
        matrix[j * (ids_length + 2) + k] = tmp;
    }
}

int main()
{
    int rows;
    Rule *rules = read_input(&rows);
    int cols = ids_length + 2;

    // build the damn matrix - each variable is a column
    double *matrix = calloc(rows * cols, sizeof(double));

    for (int i = 0; i < rows; i++)
    {
        Rule *rule = &rules[i];

        if (rule->operation == 0)
        {
            matrix[i * cols + id(rule->name)] = 1;
        }
        else if (rule->operation == 1)
        {
            matrix[i * cols + id(rule->name)] = 1;
            matrix[i * cols + id(rule->ref_a)] = -1;
        }
        else if (rule->operation == 2)
        {
            matrix[i * cols + id(rule->name)] = 2;
            matrix[i * cols + id(rule->ref_a)] = -1;
            matrix[i * cols + id(rule->ref_b)] = -1;
        }

        matrix[i * cols + ids_length] = rule->x;
        matrix[i * cols + ids_length + 1] = rule->y;
    }

    int row = 0;
    int pivot_row[IDS_LENGTH];

    for (int i = 0; i < ids_length; i++)
        pivot_row[i] = -1;

    // Gauss-Jordan - goal is to have a single 1 in every column, everything else zero
    for (int i = 0; i < ids_length; i++)
    {
        if (row >= rows)
            break;

        // find nonzero row
        for (int j = row; j < rows; j++)
        {
            if (matrix[j * cols + i] != 0)
            {
                swap_rows(matrix, row, j);
                break;
            }
        }

        if (matrix[row * cols + i] == 0)
            continue;

        // normalize the row so the column value is 1
        if (matrix[row * cols + i] != 1)
        {
            double x = matrix[row * cols + i];
            for (int j = 0; j < ids_length + 2; j++)
            {
                if (matrix[row * cols + j] != 0)
                    matrix[row * cols + j] /= x;
            }
        }

        // make all other rows in the column zero
        for (int j = 0; j < rows; j++)
        {
            if (j == row)
                continue;
            if (fabs(matrix[j * cols + i]) > 1e-9)
            {
                double x = matrix[j * cols + i] / matrix[row * cols + i];
                for (int k = 0; k < ids_length + 2; k++)
                {
                    matrix[j * cols + k] -= x * matrix[row * cols + k];
                }
            }
        }

        pivot_row[i] = row;
        row++;
    }

    // find X
    int x = pivot_row[id("X")];
    if (x >= 0)
        printf("%f, %f\n", matrix[x * cols + ids_length], matrix[x * cols + ids_length + 1]);

    free(matrix);
    free(rules);
    return 0;
}