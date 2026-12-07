#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 64
#define NAME_SIZE 32
#define MAX_NODES 1024

typedef enum
{
    AT,
    FROM,
    BETWEEN
} Operator;

typedef struct
{
    int x;
    int y;
} Point;

typedef struct
{
    char name[NAME_SIZE];
    Operator op;
    int x, y;
    char ref_a[NAME_SIZE];
    char ref_b[NAME_SIZE];
} Node;

int array_index(Node *array, int array_size, char *x)
{
    for (int i = 0; i < array_size; i++)
    {
        if (strcmp(array[i].name, x) == 0)
            return i;
    }

    return -1;
}

Point eval_node(Node *nodes, int nodes_length, Node *node)
{
    if (node->op == AT)
    {
        return (Point){node->x, node->y};
    }
    if (node->op == FROM)
    {
        int idx = array_index(nodes, nodes_length, node->ref_a);
        Point next = eval_node(nodes, nodes_length, &nodes[idx]);
        return (Point){node->x + next.x, node->y + next.y};
    }
    if (node->op == BETWEEN)
    {
        int idx1 = array_index(nodes, nodes_length, node->ref_a);
        int idx2 = array_index(nodes, nodes_length, node->ref_b);
        Point next1 = eval_node(nodes, nodes_length, &nodes[idx1]);
        Point next2 = eval_node(nodes, nodes_length, &nodes[idx2]);
        return (Point){(next1.x + next2.x) / 2, (next1.y + next2.y) / 2};
    }
    return (Point){0};
}

int main()
{
    FILE *file = fopen("../input.txt", "r");
    char line[LINE_SIZE];
    Node nodes[MAX_NODES];
    int nodes_length = 0;

    while ((fgets(line, LINE_SIZE, file)) != NULL)
    {
        Node node = {0};

        if (sscanf(line, "%s is at %d,%d", node.name, &node.x, &node.y) == 3)
        {
            node.op = AT;
        }
        else if (sscanf(line, "%s is %d,%d from %s", node.name, &node.x, &node.y, node.ref_a) == 4)
        {
            node.op = FROM;
        }
        else if (sscanf(line, "%s is between %s and %s", node.name, node.ref_a, node.ref_b) == 3)
        {
            node.op = BETWEEN;
        }
        else
        {
            perror("parsing error");
            exit(1);
        }

        nodes[nodes_length++] = node;
    }

    int idx = array_index(nodes, nodes_length, "X");
    Point result = eval_node(nodes, nodes_length, &nodes[idx]);
    printf("%d,%d", result.x, result.y);
    return 0;
}