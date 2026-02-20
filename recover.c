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

    // Create buffer to store data
    uint8_t buffer[IMGBYTE];

    // Create count for img filename and bool to detect whether an img is found
    int fNameCount = 0;
    bool imgHeader = false;

    while (fread(buffer, sizeof(uint8_t), IMGBYTE, file) == IMGBYTE)
    {
        // Create filename
        char filename[8];
        if (filename == NULL)
        {
            printf("Filename not working\n");
            return 3;
        }

        // Initiate file pointer IMG;
        FILE *img;

        if (isJPG(buffer))
        {
            // Create string file name for the img file
            sprintf(filename, "%03i.jpg", fNameCount);
            // Switch bool: from now on we' ll have a sequence of images
            imgHeader = true;

            // Case first img
            if (fNameCount == 0)
            {
                // Create new img file and store all the information in it
                img = fopen(filename, "w");
                fNameCount++;
                fwrite(buffer, sizeof(uint8_t), IMGBYTE, img);
            }
            // Case not first img
            else
            {
                // Close the previous img file and open a new one
                fclose(img);
                img = fopen(filename, "w");
                fNameCount++;
                fwrite(buffer, sizeof(uint8_t), IMGBYTE, img);
            }
        }
        // If first img is detected with bool, continue storing data into img file
        else if (imgHeader)
        {
            fwrite(buffer, sizeof(uint8_t), IMGBYTE, img);
        }
    }

    fclose(file);
}

// Detect header of jpg and return true if true
bool isJPG(uint8_t header[4])
{
    if (header[0] == 0xff && header[1] == 0xd8 && header[2] == 0xff && (header[3] & 0xf0) == 0xe0)
    {
        return true;
    }
    return false;
}