#include <stdio.h>

#define INPUT_LENGTH 1000
#define PATTERN "roygbv"
#define PATTERN_SIZE 6

int pattern_index(char c)
{
    for (int i = 0; i < PATTERN_SIZE; i++)
    {
        if (PATTERN[i] == c)
            return i;
    }

    return -1;
}

int main()
{
    char instructions[INPUT_LENGTH];

    FILE *file = fopen("../input.txt", "r");
    fgets(instructions, INPUT_LENGTH, file);

    int current_position = 0;
    long long total_distance = 0;

    char *p = instructions;

    while (*p != '\0')
    {
        int next_position = pattern_index(*p++);
        int distance = next_position - current_position;
        if (distance < 1)
            distance += PATTERN_SIZE;

        total_distance += distance;
        current_position = next_position;
    }

    printf("%lld", total_distance);
    return 0;
}