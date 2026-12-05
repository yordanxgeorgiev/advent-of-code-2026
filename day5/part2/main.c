#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long replace_numbers(long long x, char a, char b)
{
    char digits[32];

    snprintf(digits, 32, "%lld", x);

    for (int i = 0; digits[i] != '\0'; i++)
    {
        if (digits[i] == a)
            digits[i] = b;
    }

    return atoll(digits);
}

long long to_octal(long long x)
{
    char digits[32];
    snprintf(digits, 32, "%llo", (unsigned long long)x);
    return atoll(digits);
}

long long apply_operator(long long x, char *op)
{
    if (strcmp(op, "[/2]") == 0)
        return x / 2;
    if (strcmp(op, "[0->1]") == 0)
        return replace_numbers(x, '0', '1');
    if (strcmp(op, "[1->9]") == 0)
        return replace_numbers(x, '1', '9');
    if (strcmp(op, "[bksp]") == 0)
        return x / 10;
    if (strcmp(op, "[*5]") == 0)
        return x * 5;
    if (strcmp(op, "[2]") == 0)
        return x * 10 + 2;
    if (strcmp(op, "[9]") == 0)
        return x * 10 + 9;
    if (strcmp(op, "[*8]") == 0)
        return x * 8;
    if (strcmp(op, "[oct]") == 0)
        return to_octal(x);
    return x;
}

int compare_ints(const void *a, const void *b)
{
    long long x = *(long long *)a;
    long long y = *(long long *)b;

    if (x > y)
        return 1;
    if (y > x)
        return -1;
    return 0;
}

int main()
{
    char *operators[] = {"[/2]", "[0->1]", "[1->9]", "[bksp]", "[*5]", "[2]", "[9]", "[*8]", "[oct]"};
    int n_operators = 9;

    int stack[9000];
    stack[0] = 0;
    int stack_top = 0;
    bool visited[9999] = {0};

    long long result = 0;

    while (stack_top > -1)
    {
        int n = stack[stack_top--];

        if (visited[n])
            continue;

        for (int i = 0; i < n_operators; i++)
        {
            long long next = apply_operator(n, operators[i]);
            if (next != n && next < 10000 && !visited[next])
                stack[++stack_top] = next;
        }

        result += n;
        visited[n] = 1;
    }

    printf("%lld\n", result);
    return 0;
}