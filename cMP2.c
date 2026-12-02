#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <windows.h>

extern void asmSumOfArray(double* image, uint8_t* IntegerImage, long long int height, long long int width);

// call the function in asmMP2.asm
void imgCvtGrayDoubleToInt(double* image, uint8_t* IntegerImage, long long int height, long long int width) {
    asmSumOfArray(image, IntegerImage, height, width);
}

// c version of the conversion function
void c_imgCvtGrayDoubleToInt(double* image, uint8_t* IntegerImage, long long int height, long long int width) {
    long long int size = height * width;
    for (long long int i = 0; i < size; i++) {
        IntegerImage[i] = (uint8_t)llround(image[i] * 255.0);
    }
}

// reads a whole line into str
void scanfStr(char* str) {
    char temp;
    int i = 0;
    do {
        scanf_s("%c", &temp, 1);
        if (temp == '\n' && i == 0)
            scanf_s("%c", &temp, 1);
        if (temp != '\n') {
            str[i] = temp;
            i++;
        }
    } while (temp != '\n' && i < 100); //limit input to 100
    str[i] = '\0';
}

// checks if every character in str is a digit '0' to '9'
int isValidPositiveInt(char* str) {
    int len = (int)strlen(str);
    int r = 1;

    if (len == 0) {
        r = 0;
    } else {
        for (int i = 0; i < len && r == 1; i++) {
            if (!(str[i] >= '0' && str[i] <= '9')) {
                r = 0; // Rejects letters, spaces, negatives, and decimals
            }
        }
    }
    return r;
}

// converts validated digit string to long long int
long long int convertToLongLong(char* str) {
    int len = (int)strlen(str) - 1;
    long long int num = 0;
    long long int place = 1;

    for (int i = len; i >= 0; i--) {
        int digit = str[i] - '0';
        num += place * digit;
        place *= 10;
    }
    return num;
}

// prompts until user enters a valid positive integer (no letters, decimals, or 0)
void scanfPositiveInt(long long int* number, char* promptMessage) {
    char input[101];
    int valid = 0;

    while (!valid) {
        printf("%s", promptMessage);
        scanfStr(input);

        if (isValidPositiveInt(input) == 1) {
            *number = convertToLongLong(input);
            if (*number > 0) {
                valid = 1;
            } else {
                printf("Error: Number must be greater than 0!\n");
            }
        } else {
            printf("Error: Please enter a valid positive integer only!\n");
        }
    }
}

// checks if str is a valid non-negative floating-point number
int isValidDouble(char* str) {
    int len = (int)strlen(str);
    int dotCount = 0;
    int digitCount = 0;
    int r = 1;

    if (len == 0) {
        r = 0;
    } else {
        for (int i = 0; i < len && r == 1; i++) {
            if (str[i] >= '0' && str[i] <= '9') {
                digitCount++;
            } else if (str[i] == '.') {
                dotCount++;
                if (dotCount > 1)
                    r = 0; // More than one decimal point
            } else {
                r = 0; // Invalid character
            }
        }
        if (digitCount == 0)
            r = 0; // Rejects lone "."
    }
    return r;
}

// prompts until user enters a valid float/double between 0.0 and 1.0
void scanfPixelDouble(double* number, char* promptMessage) {
    char input[101];
    int valid = 0;

    while (!valid) {
        printf("%s", promptMessage);
        scanfStr(input);

        if (isValidDouble(input) == 1) {
            *number = atof(input);
            if (*number >= 0.0 && *number <= 1.0) {
                valid = 1;
            } else {
                printf("Error: Pixel value must be between 0.0 and 1.0!\n");
            }
        } else {
            printf("Error: Please enter a valid float/double!\n");
        }
    }
}

void run_benchmark_and_test(long long int height, long long int width, int runs, int manual_mode) {
    long long int size = height * width;

    double* DoubleImage = (double*)malloc(size * sizeof(double));
    uint8_t* IntegerImage = (uint8_t*)malloc(size * sizeof(uint8_t));
    uint8_t* ExpectedImage = (uint8_t*)malloc(size * sizeof(uint8_t));

    if (!DoubleImage || !IntegerImage || !ExpectedImage) {
        printf("Error: Memory allocation failed for %lld x %lld.\n", height, width);
        free(DoubleImage);
        free(IntegerImage);
        free(ExpectedImage);
        return;
    }

    if (manual_mode) {
        printf("Enter %lld pixel values (0.0 to 1.0):\n", size);
        for (long long int i = 0; i < size; i++) {
            char prompt[64];
            snprintf(prompt, sizeof(prompt), "Pixel [%lld][%lld]: ", i / width, i % width);
            scanfPixelDouble(&DoubleImage[i], prompt);
        }
    } else {
        for (long long int i = 0; i < size; i++) {
            DoubleImage[i] = ((double)rand() / RAND_MAX);
        }
    }

    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);

    // 1. Time ASM kernel ONLY across 30 runs
    double total_asm_ms = 0.0;
    for (int r = 0; r < runs; r++) {
        //start timer
        QueryPerformanceCounter(&start);
        //call function
        imgCvtGrayDoubleToInt(DoubleImage, IntegerImage, height, width);
        //end timer
        QueryPerformanceCounter(&end);
        total_asm_ms += (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
    }

    // 2. Time C reference kernel across 30 runs
    double total_c_ms = 0.0;
    for (int r = 0; r < runs; r++) {
        QueryPerformanceCounter(&start);
        c_imgCvtGrayDoubleToInt(DoubleImage, ExpectedImage, height, width);
        QueryPerformanceCounter(&end);
        total_c_ms += (double)(end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;
    }

    // 3. Full array correctness check
    long long int correct = 0;
    for (long long int i = 0; i < size; i++) {
        if (IntegerImage[i] == ExpectedImage[i]) {
            correct++;
        }
    }

    // display 2d preview (only for smaller sizes)
    if (manual_mode || size <= 25) {
        printf("\nConverted 2D Output:\n");
        for (long long int i = 0; i < height; i++) {
            for (long long int j = 0; j < width; j++) {
                printf("%3u ", IntegerImage[i * width + j]);
            }
            printf("\n");
        }
    } else {
    // display 2d preview (only first few pixels)
        int preview_limit = 3;
        int check_values = (size > preview_limit ? preview_limit : (int)size);
        printf("\nFirst %d Pixels Preview:\n", check_values);
        for (int i = 0; i < check_values; i++) {
            printf("Expected: %3u | Output: %3u\n", ExpectedImage[i], IntegerImage[i]);
        }
    }

    printf("\n--- Results for %lld x %lld (%lld pixels, %d runs) ---\n", height, width, size, runs);
    printf("Average ASM Execution Time: %.6f ms\n", total_asm_ms / runs);
    printf("Average C Execution Time:   %.6f ms\n", total_c_ms / runs);
    printf("Correctness Score:          %lld / %lld (%s)\n\n",
           correct, size, (correct == size) ? "PASS" : "FAIL");

    free(DoubleImage);
    free(IntegerImage);
    free(ExpectedImage);
    //free da memoriiii
}

int main() {
    srand(42);
    //42 the answer to life. 
    int runs = 30;

    // benchmark for 10x10, 100x100, and 1000x1000
    printf("=== Required Benchmark Suite (30 Runs Each) ===\n");
    run_benchmark_and_test(10, 10, runs, 0);
    run_benchmark_and_test(100, 100, runs, 0);
    run_benchmark_and_test(1000, 1000, runs, 0);

    // custom manual testing (optional) 
    printf("=== Custom User Input Test ===\n");
    long long int height, width, mode;

    scanfPositiveInt(&height, "Enter the height: ");
    scanfPositiveInt(&width, "Enter the width: ");

    do {
        scanfPositiveInt(&mode, "Select pixel input mode (1 = Random, 2 = Manual): ");
        if (mode < 1 || mode > 2)
            printf("Error: Please enter 1 or 2 only!\n");
    } while (mode < 1 || mode > 2);

    run_benchmark_and_test(height, width, runs, (mode == 2) ? 1 : 0);

    return 0;
}