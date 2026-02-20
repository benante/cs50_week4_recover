#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#define IMGBYTE 512

bool isJPG(uint8_t header[4]);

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
    // Create count for img filename
    int fNameCount = 0;

    while (fread(buffer, sizeof(uint8_t), IMGBYTE, file) == IMGBYTE)
    {
        // Create filename
        char filename[8];

        if (filename == NULL)
        {
            printf("Filename not working\n");
            return 3;
        }
        if (isJPG(buffer))
        {

            sprintf(filename, "%03i.jpg", fNameCount);
            fNameCount++;

            // Create new img file and store all the information in it
            FILE *img = fopen(filename, "w");
            fwrite(buffer, sizeof(uint8_t), IMGBYTE, img);
            // fclose(img);
        }
    }

    fclose(file);
}

// Read 512 bytes into buffer
// If start of new JPEG (with header)
//      IF first jpeg
//      ...
//      else, if a new jpeg, close the file you've just been writing to and create a new one
//      ELSE
//      If already found JPEG
//      keep writing into it
// Close files
// rm *.jpg

bool isJPG(uint8_t header[4])
{
    if (header[0] == 0xff && header[1] == 0xd8 && header[2] == 0xff && (header[3] & 0xf0) == 0xe0)
    {
        printf("Img found\n");
        return true;
    }
    return false;
}