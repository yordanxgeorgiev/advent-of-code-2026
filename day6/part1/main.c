#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 32
#define GRAPH_CAPACITY 2400

typedef struct
{
    int id;
    int neighbours[4];
    int degree;
} Node;

bool array_contains(int *array, int array_size, int x)
{
    for (int i = 0; i < array_size; i++)
    {
        if (array[i] == x)
            return 1;
    }

    return 0;
}

void find_corners(Node *graph, Node *corners[4])
{
    int corners_size = 0;

    for (int i = 0; i < GRAPH_CAPACITY; i++)
    {
        Node *node = &graph[i];
        if (node->id == 0)
            continue;
        if (node->degree == 2)
            corners[corners_size++] = node;
    }
}

Node *next_corner(Node *graph, Node *corner)
{
    Node *left = &graph[corner->neighbours[0]];
    Node *right = &graph[corner->neighbours[1]];

    for (int i = 0; i < left->degree; i++)
    {
        if (left->neighbours[i] == corner->id)
            continue;

        for (int j = 0; j < right->degree; j++)
        {
            if (left->neighbours[i] == right->neighbours[j])
                return &graph[left->neighbours[i]];
        }
    }

    return NULL;
}

void prune(Node *graph, Node *x, int y)
{
    for (int i = 0; i < x->degree - 1; i++)
    {
        if (x->neighbours[i] == y)
        {
            for (int j = i; j < x->degree - 1; j++)
            {
                x->neighbours[j] = x->neighbours[j + 1];
            }

            x->neighbours[--x->degree] = 0;
            return;
        }
    }
}

int main()
{
    FILE *file = fopen("../input.txt", "r");
    char line[LINE_SIZE];
    Node graph[GRAPH_CAPACITY] = {0};

    // build the graph
    while ((fgets(line, LINE_SIZE, file)) != NULL)
    {
        char *left = strtok(line, "-");
        char *right = strtok(NULL, "-");
        int node_id = atoi(left);
        Node *node = &graph[node_id];
        node->id = node_id;
        char *token = strtok(right, ",");

        while (token != NULL)
        {
            int neighbour_id = atoi(token);
            Node *neighbour = &graph[neighbour_id];
            neighbour->id = neighbour_id;
            if (!array_contains(node->neighbours, node->degree, neighbour_id))
                node->neighbours[node->degree++] = neighbour_id;
            if (!array_contains(neighbour->neighbours, neighbour->degree, node_id))
                neighbour->neighbours[neighbour->degree++] = node_id;

            token = strtok(NULL, ",");
        }

        graph[node->id] = *node;
    }

    Node *corners[4];
    find_corners(graph, corners);

    // move the corners towards the center of the square
    while (!(corners[0]->id == corners[1]->id && corners[1]->id == corners[2]->id && corners[2]->id == corners[3]->id))
    {
        for (int i = 0; i < 4; i++)
        {
            Node *corner = corners[i];
            Node *left = &graph[corner->neighbours[0]];
            Node *right = &graph[corner->neighbours[1]];
            Node *next = next_corner(graph, corner);

            if (next->degree < 4)
            {
                printf("result: %d", next->id);
                return 0;
            }

            prune(graph, next, left->id);
            prune(graph, next, right->id);
            corners[i] = next;
        }
    }

    return 0;
}