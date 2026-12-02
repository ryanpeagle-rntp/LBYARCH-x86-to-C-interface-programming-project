# LBYARCH x86-to-C Interface Programming Project: Specifications

## Introduction
A grayscale image is internally represented as a 2-dimensional array. Its size is defined by the number of pixels in a row (**width**) and the number of pixels in a column (**height**), where each cell represents the pixel value. Pixel values in grayscale represent white, black, and shades of gray using different numerical data types depending on the library used.

Some image processing libraries represent grayscale images using double-precision floating-point values between `0` and `1`:
* `0` for black
* `1` for white
* `0.25` for lighter gray
* `0.75` for darker gray
* All other gray values in between

**Example Double-Precision Float Image:**
```text
0.25, 0.35, 0.45, 0.33
0.55, 0.65, 0.75, 0.33
0.85, 0.95, 0.15, 0.33
```

Other libraries represent grayscale images using 8-bit unsigned integers (`uint8`):
* `0` for black
* `255` for white
* `64` for lighter gray
* `191` for darker gray
* All other gray values in between

**Example 8-bit Unsigned Integer Image:**
```text
64,  89,  114, 84
140, 166, 191, 84
216, 242, 38,  84
```

To enable using different image processing libraries simultaneously, conversion from one format to the other must be performed. Map the **double-precision float-based** grayscale image to a **uint8-based integer** representation using the following ratio and proportion equation:

$$\frac{f}{i} = \frac{1}{255}$$

Where:
* $f$ is the double-precision float pixel value
* $i$ is the integer-based pixel value

---

## Task
Implement a program that converts the grayscale image representation from double-precision floating-point to 8-bit unsigned integer using C and x86-64 assembly language. Implement the function **`imgCvtGrayDoubleToInt()`**.

### Hardware & Instruction Requirements
* **Required** to use functional scalar SIMD registers (`xmm0`–`xmm15`).
* **Required** to use functional scalar SIMD floating-point instructions (e.g., `movsd`, `mulsd`, `addsd`, `cvttsd2si` / `cvtsd2si`).

### Input
* `height` (integer)
* `width` (integer)
* Double-precision float pixel values (`0.0` to `1.0`)

**Example Input:**
```text
3 4
0.25 0.35 0.45 0.33
0.55 0.65 0.75 0.33
0.85 0.95 0.15 0.33
```

### Output
* Integer pixel values (`uint8`, `0` to `255`)

**Example Output:**
```text
64,  89,  114, 84
140, 166, 191, 84
216, 242, 38,  84
```

---

## Implementation & Testing Requirements

1. **C Responsibilities:** C is responsible for collecting the inputs, allocating memory spaces for the images, and printing the outputs.
2. **x86-64 Assembly Responsibilities:** The function implemented in assembly is responsible for calculating and converting the data type from the input double-precision float pixels into the output integer pixels.
3. **Benchmark Image Sizes:** Time the assembly function **only** for input image sizes $\text{width} \times \text{height} = \{10 \times 10,\ 100 \times 100,\ \text{and } 1000 \times 1000\}$. If $1000 \times 1000$ is impossible, you may reduce it to the maximum size your machine can support. A random number generator may be used to generate pixel values for the input.
4. **Averaging Runs:** You must run each test case **at least 30 times** to compute the average execution time.
5. **Data Initialization:** For the benchmark data, you may initialize each pixel with the same or different random values.
6. **Correctness Verification:** You must verify the correctness of your output.
7. **GitHub Deliverables** *(ensure the repository is publicly accessible)*:
   * **a.) GitHub `README.md` containing:**
     * **i.)** Execution time results (C and x86-64) and a short performance analysis.
     * **ii.)** Screenshot(s) of the program output including the correctness check.
     * **iii.)** Link to a short video (5–10 minutes) showing your source code, compilation, and execution of the C and x86-64 program.
   * **b.) Complete Project Files:** Submit all files needed to load, compile, and execute your project (C source code, x86-64 assembly source code, and all required Visual Studio project/solution files).