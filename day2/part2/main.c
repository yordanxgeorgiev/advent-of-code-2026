#include <stdio.h>

#define INPUT_LENGTH 971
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

    int counter[PATTERN_SIZE] = {0};
    char *p = instructions;

    while (*p != '\0')
        counter[pattern_index(*p++)]++;

    int current_position = 0;
    long long total_distance = 0;
    
    for(int i = 0; i < INPUT_LENGTH; i++)
    {
        for(int distance = PATTERN_SIZE; distance > 0; distance--)
        {
            int next_position = (current_position + distance) % PATTERN_SIZE;
            
            if(counter[next_position] > 0)
            {
                total_distance += distance;
                current_position = next_position;
                counter[next_position]--;
                break;
            }
        }
    }

    printf("%lld", total_distance);
    return 0;
}