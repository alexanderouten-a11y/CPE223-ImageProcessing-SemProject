#include "lowPassFilter.h"
#include <stdio.h>

void lowPass(int width, int height, image) {

    int imageMargin[height][width];

    double kernel[3][3] = {

    {1/9, 1/9, 1/9},
    {1/9, 1/9, 1/9},
    {1/9, 1/9, 1/9}

    };

    int kernelAccum = 0;

    for (int i = 0; i < height; ++i) { // going through img row

        for (int j = 0; j < width; ++j) { //  going through img col.

              kernelAccum = 0; // reset each row sum

              for (int k = 0; k < 3; ++k) { // going through each kernel row

                for (int h = 0; h < 3; ++h) { // going through each kernel col.

                   int nborR = i + (k - 1);
                                        // valid positions from center of kernel
                   int nborC = j + (h - 1);

                    if (nborR >= 0 && nborR < height && nborC >= 0 && nborC < width) { // check if img inside kernel

                        kernelAccum  += imageMargin[i][j] * kernel[k][j]; // do convolution

                    }

                    }
                imageMargin[i][j] = kernelAccum; // set image pixel to convolution output
                }

              }

        }

    }









