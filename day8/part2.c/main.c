
#include <stdio.h>
#include <string.h>

// char *seed = "abcde";
// int seed_length = 5;
// long long password_start = 100000000000060LL;
// int password_length = 8;

char *seed = "kpscdgjf";
int seed_length = 8;
long long password_start = 100000000001449LL;
int password_length = 16;

// steps = how many steps we need to cover index i
// length = the length of the seed after step `steps - 1`
char solve(long long i, int steps, long long length)
{
    while(i >= seed_length)
    {
        if(i >= length)
        {
            // i = (steps - 1) + steps - (i - length) - 1;
            i = 2 * steps - i + length - 2;
        }

        length -= steps - 1;
        steps--;
    }

    return seed[i];
}

int main()
{
    int steps = 0;
    long long length = seed_length;

    while(length < password_start + password_length)
    {
        steps++;
        length += steps;
    }

    // printf("%d\n", steps);

    for(int i = 0; i < password_length; i++)
    {
        printf("%c", solve(password_start -1 + i, steps, length - steps));
    }
    printf("\n");

    return 0;
}