#include <stdbool.h>
#include <stdio.h>
#include <string.h>

int main()
{
    FILE *file = fopen("../input.txt", "r");
    char barcode[12];
    char instruction[12];

    int result = 0;

    while(fgets(barcode, 12, file) != NULL)
    {
        size_t barcode_length = strlen(barcode) - 1;
        bool failed = 0;

        for(int instruction_length = 1; instruction_length < barcode_length; instruction_length++)
        {
            memset(instruction, '?', instruction_length);
            failed = 0;

            for(int barcode_index = 0; barcode_index < barcode_length; barcode_index++)
            {
                char instruction_char = instruction[barcode_index % instruction_length];
                char barcode_char = barcode[barcode_index];

                if(instruction_char == '?')
                    instruction[barcode_index % instruction_length] = barcode_char;
                else if(instruction_char != barcode_char && barcode_char != '?')
                {
                    failed = 1;
                    break;
                }
            }
            
            if(!failed)
            {
                result += instruction_length;
                // printf("%d\n", instruction_length);
                break;
            }
        }

        if(failed)
        {
            result += barcode_length;
            // printf("%zu\n", barcode_length);
        }
    }

    printf("result: %d\n", result);
    return 0;
}