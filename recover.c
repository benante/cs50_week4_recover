#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define IMGBYTE 512

int main(int argc, char *argv[])
{
    // Accept a single command
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open memory card
    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("Error into opening file\n");
        return 2;
    }

    uint8_t buffer[IMGBYTE];

    fclose(file);
}