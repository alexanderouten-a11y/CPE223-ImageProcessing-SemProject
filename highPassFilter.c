#include <stdio.h>
#include "highPassFilter.h"

/* High pass image filter using a 3x3 kernel, implicit zero padding, and domain clamping  */

void highPass(int width, int height, unsigned char image[][MAX_WIDTH]) {

    int nborR;
    int nborC;
    static unsigned char dumOutput[MAX_HEIGHT][MAX_WIDTH];

    int kernel[3][3] = {

    {0, -1, 0},
    {-1, 4, -1},
    {0, -1, 0}

    };

    int kernelAccum = 0;
    for (int i = 0; i < height; ++i) { // going through img row

        for (int j = 0; j < width; ++j) { //  going through img col.

        kernelAccum = 0; // reset each pixel sum

              for (int k = 0; k < 3; ++k) { // going through each kernel row

                    for (int h = 0; h < 3; ++h) { // going through each kernel col.

                        // valid positions from kernel
                        nborR = i + (k - 1);
                        nborC = j + (h - 1);

                        if (nborR >= 0 && nborR < height && nborC >= 0 && nborC < width) { // check if img inside kernel

                            kernelAccum  += image[nborR][nborC] * kernel[k][h]; // do convolution

                        }

                    }

              }
        // avoid wrap around issues by restricting domain to unsigned char (0-255)
        if (kernelAccum < 0)   kernelAccum = 0;
        if (kernelAccum > 255) kernelAccum = 255;

        dumOutput[i][j] = kernelAccum; // use dummy to store convolution output

        }

    }

    for (int i = 0; i < height; ++i) {

        for (int j = 0; j < width; ++j) {

            image[i][j] = dumOutput[i][j]; // finishing by copying dummy's data into source

        }
    }
}
