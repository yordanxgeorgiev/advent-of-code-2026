#include <stdio.h>

#define MAX_N 1000

void heappush(int *heap_numbers, int *heap_counts, int n, int count)
{
    if (heap_counts[0] < count)
    {  
        heap_counts[2] = heap_counts[1];
        heap_counts[1] = heap_counts[0];
        heap_counts[0] = count;

        heap_numbers[2] = heap_numbers[1];
        heap_numbers[1] = heap_numbers[0];
        heap_numbers[0] = n;
    }
    else if (heap_counts[1] < count)
    {
        heap_counts[2] = heap_counts[1];
        heap_counts[1] = count;

        heap_numbers[2] = heap_numbers[1];
        heap_numbers[1] = n;
    }
    else if (heap_counts[2] < count)
    {
        heap_counts[2] = count;
        heap_numbers[2] = n;
    }
}

int main()
{
    FILE *file = fopen("../input.txt", "r");

    int n = 0;
    int counter[MAX_N] = {0};

    while ((fscanf(file, "%d", &n)) == 1)
        counter[n]++;

    int heap_numbers[3] = {0};
    int heap_counts[3] = {0};

    for (int i = 100; i < MAX_N; i++)
    {
        if (counter[i] == 0)
            continue;
        heappush(heap_numbers, heap_counts, i, counter[i]);
    }

    long long result = heap_numbers[0] * heap_numbers[1] * heap_numbers[2];

    printf("%d %d %d\n", heap_numbers[0], heap_numbers[1], heap_numbers[2]);
    printf("%lld\n", result);
    return 0;
}