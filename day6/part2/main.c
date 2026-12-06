#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_SIZE 32
#define GRAPH_CAPACITY 2400
#define QUEUE_CAPACITY 128

typedef struct
{
    int id;
    int neighbours[4];
    int degree;
} Node;

typedef struct
{
    int data[QUEUE_CAPACITY];
    int front;
    int back;
    int size;
} Queue;

void queue_put(Queue *queue, int x)
{
    if (queue->size >= QUEUE_CAPACITY)
    {
        perror("queue overflow");
        exit(1);
    }
    queue->data[queue->back] = x;
    queue->back++;
    if (queue->back >= QUEUE_CAPACITY)
        queue->back = 0;
    queue->size++;
}

int queue_get(Queue *queue)
{
    if (queue->size == 0)
    {
        perror("empty queue");
        exit(1);
    }

    int result = queue->data[queue->front];

    queue->front++;
    if (queue->front >= QUEUE_CAPACITY)
        queue->front = 0;

    queue->size--;
    return result;
}

bool array_contains(int *array, int array_size, int x)
{
    for (int i = 0; i < array_size; i++)
    {
        if (array[i] == x)
            return 1;
    }

    return 0;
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
    }

    // BFS to find the distance from 2026 to 1, 2 & 3
    Queue *queue = malloc(sizeof(Queue));
    queue->size = 0;
    queue->front = 0;
    queue->back = 0;

    int visited[GRAPH_CAPACITY] = {0};
    queue_put(queue, 2026);
    int d1 = 0, d2 = 0, d3 = 0;

    int distance = 0;
    while (d1 == 0 || d2 == 0 || d3 == 0)
    {
        printf("distance: %d, queue size: %d\n", distance, queue->size);
        int queue_size = queue->size;

        for (int i = 0; i < queue_size; i++)
        {
            int node_id = queue_get(queue);
            if (visited[node_id])
                continue;
            visited[node_id] = 1;

            if (node_id == 1)
                d1 = distance;
            else if (node_id == 2)
                d2 = distance;
            else if (node_id == 3)
                d3 = distance;

            Node *node = &graph[node_id];
            for (int j = 0; j < node->degree; j++)
            {
                if (node->neighbours[j] != node_id && !visited[node->neighbours[j]])
                    queue_put(queue, node->neighbours[j]);
            }
        }

        distance++;
    }

    // d1: 39, d2: 8, d3: 43
    printf("d1: %d, d2: %d, d3: %d", d1, d2, d3);

    return 0;
}