
#include <stdio.h>
#include <string.h>

int main()
{
    char *seed = "kpscdgjf";
    int seed_length = 8;

    int password_start = 1449;
    int password_length = 16;

    // char *seed = "abcde";
    // int seed_length = 5;

    // int password_start = 60;
    // int password_length = 8;

    char result[1600];
    int result_length = seed_length;
    strcpy(result, seed);

    int step = 1;

    while(result_length < password_start + password_length)
    {
        for(int i = 0; i < step; i++)
        {
            result[result_length + step - i - 1] = result[step + i - 1];
        }
        result_length += step;
        step++;
    }

    for(int i = 0; i < password_length; i++)
    {
        printf("%c", result[password_start + i - 1]);
    }

    return 0;
}