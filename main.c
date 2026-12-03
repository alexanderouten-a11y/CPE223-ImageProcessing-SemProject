/*
 * main.c - Example: read an image and save it
 * CPE 223 - Engineering Programming II, Fall 2026
 *
 * Shows how to use image_io:
 *   readImage()  loads a JPG, PNG, BMP or PGM file into a 2D array (grayscale)
 *   writeImage() saves a 2D array as a PNG, JPG or BMP file
 */

#include <stdio.h>
#include "image_io.h"
#include "lowPassFilter.h"
#include "highPassFilter.h"
#include "HistEq.h"

/* static: image arrays are too large for local (stack) variables */
static unsigned char image[MAX_HEIGHT][MAX_WIDTH];

int main(void)
{
    /* Declare */
    char filename[100];
    int width, height;
    int select = 0;
    int amount;

    /* Input: read the image file */
    printf("Image file (e.g. images/cat.jpg): ");
    scanf("%99s", filename);
    if (!readImage(filename, image, &width, &height)) {
        return 1;
    }

    /* Process: the image is now a 2D array of pixels, 0 (black) to 255 (white) */
    printf("Loaded %s: %d x %d pixels\n", filename, width, height);
    printf("Top-left pixel:  %d\n", image[0][0]);
    printf("Center pixel:    %d\n", image[height / 2][width / 2]);

    //prompt for menu
    printf("Please choose the corresponding number to select a filter or leave:\n");
    printf("1: Low Pass Filter\n");
    printf("2: High Pass Filter\n");
    printf("3: Histogram Equalization Filter\n");
    printf("4: End Filter\n");

    //menu loop with input validation
    while (select != 4) {
        scanf("%d", &select);
        if (select == 1) {
            printf("Thank you for choosing: Low Pass Filter!\n");

            printf("Once or Twice? (Type 1 or 2)\n");
            scanf("%d", &amount);
            if (amount == 1) {
                lowPass(width, height, image);
            }
            else if (amount == 2) {
                lowPass(width, height, image);
                lowPass(width, height, image);
            }
            else {
                printf("ERROR\n");
            }

            if (!writeImage("output/result2.png", image, width, height)) {
                return 1;
            }
            printf("Saved output/result2.png\n");
        }
        else if (select == 2) {
            printf("Thank you for choosing: High Pass Filter!\n");

            printf("Once or Twice? (Type 1 or 2)\n");
            scanf("%d", &amount);
            if (amount == 1) {
                lowPass(width, height, image);
            }
            else if (amount == 2) {
                highPass(width, height, image);
                highPass(width, height, image);
            }
            else {
                printf("ERROR\n");
            }

            if (!writeImage("output/result2.png", image, width, height)) {
                return 1;
            }
            printf("Saved output/result2.png\n");
        }
        else if (select == 3) {
            printf("Thank you for choosing: Histogram Equalization Filter!\n");

            printf("Once or Twice? (Type 1 or 2)\n");
            scanf("%d", &amount);
            if (amount == 1) {
                lowPass(width, height, image);
            }
            else if (amount == 2) {
                HistEq(width, height, image);
                HistEq(width, height, image);
            }
            else {
                printf("ERROR\n");
            }

            if (!writeImage("output/result2.png", image, width, height)) {
                return 1;
            }
            printf("Saved output/result2.png\n");
        }
        else if (select == 4) {
            printf("Goodbye!\n");
            break;
        }
        else {
            printf("ERROR: INVALID PROMPT\n");
        }
    }

    return 0;
}
