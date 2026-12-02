#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

extern void asmSumOfArray(double* image, uint8_t* IntegerImage, long long int height, long long int width);

int main() {
    long long int height, width;

    printf("Enter the height: \n");
    scanf_s("%lld", &height);

    printf("Enter the width: \n");
    scanf_s("%lld", &width);

    long long int size = height * width;

    double* DoubleImage = (double*)malloc(size * sizeof(double));
    uint8_t* IntegerImage = (uint8_t*)malloc(size * sizeof(uint8_t));

    for (int i = 0; i < size; i++) {
        DoubleImage[i] = ((double)rand() / RAND_MAX); //this is for values from 0 to 1
        //If you want 0.00 to 1, switch it to ((double)rand() % 101/ 100)
    }   

    asmSumOfArray(DoubleImage, IntegerImage, height, width);
    printf("\n\n");

    int correct = 0;
    int check_values = (size > 10 ? 10 : size);
    for (int i = 0;  i < check_values; i++) {
        uint8_t expected = (uint8_t)llround(DoubleImage[i] * 255.0);
        uint8_t output = IntegerImage[i];
        printf("Expected:%u Output:%u", expected,output );
        printf("\n");

        if (output == expected) {
            correct++;
        }
    }

    printf("%d / %d", correct, check_values); //I just did total score instead of an error using bool

    free(DoubleImage);
    free(IntegerImage);
    return 0;
}