#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_BARCODE_LENGTH 24000
#define MAX_INSTRUCTION_LENGTH 1600

int main()
{
    char input_row[12];
    char barcode[MAX_BARCODE_LENGTH];

    FILE *file = fopen("../input.txt", "r");

    while (fgets(input_row, 12, file) != NULL)
    {
        input_row[strcspn(input_row, "\n")] = '\0';
        strcat(barcode, input_row);
    }

    size_t barcode_length = strlen(barcode);
    char instruction[MAX_INSTRUCTION_LENGTH];
    int result = 0;
    bool failed = 0;

    for (int instruction_length = 1; instruction_length < barcode_length; instruction_length++)
    {
        memset(instruction, '?', instruction_length);
        failed = 0;

        for (int barcode_index = 0; barcode_index < barcode_length; barcode_index++)
        {
            char instruction_char = instruction[barcode_index % instruction_length];
            char barcode_char = barcode[barcode_index];

            if (instruction_char == '?')
                instruction[barcode_index % instruction_length] = barcode_char;
            else if (instruction_char != barcode_char && barcode_char != '?')
            {
                failed = 1;
                break;
            }
        }

        if (!failed)
        {
            result = instruction_length;
            break;
        }
    }

    if (failed)
        result = barcode_length;

    printf("result: %d\n", result);
    return 0;
}