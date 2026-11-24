#include "HistEq.h"
#include <stdio.h>
#include <math.h>


void HistEq(int width, int height, unsigned char image[][MAX_WIDTH]) {

    unsigned char histedVal[256] = {0};
    int histIntensity[256] = {0};
    double histProb[256] = {0};
    double histCumulative = 0.0;
    int totalPixel = width * height;

    for (int i = 0; i < height; ++i) { // going through img row

        for (int j = 0; j < width; ++j) { //  going through img col.

                /* Calculating total amount of different pixel intensities
                   by mapping image value accrual onto histIntensity
                */
                histIntensity[image[i][j]] += 1;
        }

    }

    for (int k = 0; k < 256; ++k) { // going through intensity pixel counts

        /* Calculating probablity of different pixel intensities
           by mapping the probability from each histIntensity count
           into histProb
        */
        histProb[k] = (double)histIntensity[k]/totalPixel;

    }

    for (int h = 0; h < 256; ++h) { // going through intensity pixel counts

        // sum up all probability
        histCumulative += histProb[h];
        // get intensity to proper range
        histedVal[h] = (unsigned char)floor( (histCumulative * 255) );
    }

    for (int i = 0; i < height; ++i) { // going through img row

        for (int j = 0; j < width; ++j) { //  going through img col.

                // dump new data into image
                image[i][j] = histedVal[image[i][j]];
        }

    }

}
