# LBYARCH x86-to-C Interface Programming Project: Grayscale Image Conversion

## Group Members
* Charlemagne Hayden Lazaro
* Ryan Nathan Paguila

## Project Overview
This project implements a grayscale image format converter from **double-precision floating-point** (`0.0` to `1.0`) to **8-bit unsigned integer** (`0` to `255`) using C and x86-64 assembly (`imgCvtGrayDoubleToInt()`).

Each pixel is mapped using the ratio and proportion equation (floor is shown here but in essence we just too the truncate route instead of rounding):

$$i = \lfloor f \times 255 \rfloor$$

* **C Program (`cMP2.c`):** Handles input validation, dynamic memory allocation, random/manual pixel initialization, correctness verification against a C reference implementation, and high-resolution execution timing (`QueryPerformanceCounter`).
* **x86-64 Assembly Kernel (`asmMP2.asm`):** Performs the conversion using functional scalar SIMD registers (`xmm0`, `xmm1`) and scalar SIMD floating-point instructions (`movsd`, `mulsd`, `cvttsd2si`).

---

## Execution Time Comparison (Average of 30 Runs)

### Debug Mode
| Image Size ($W \times H$) | Total Pixels | C Kernel Avg Time (ms) | x86-64 ASM Kernel Avg Time (ms) | Correctness Check |
| :--- | :--- | :--- | :--- | :--- |
| $10 \times 10$ | 100 | `0.000093` | `0.000603` | PASS |
| $100 \times 100$ | 10,000 | `0.004700` | `0.043003` | PASS |
| $1000 \times 1000$ | 1,000,000 | `0.747603` | `4.338580` | PASS |

### Release Mode
| Image Size ($W \times H$) | Total Pixels | C Kernel Avg Time (ms) | x86-64 ASM Kernel Avg Time (ms) | Correctness Check |
| :--- | :--- | :--- | :--- | :--- |
| $10 \times 10$ | 100 | `0.000090` | `0.000380` | PASS |
| $100 \times 100$ | 10,000 | `0.006670` | `0.030837` | PASS |
| $1000 \times 1000$ | 1,000,000 | `0.802577` | `3.232350` | PASS |

---

## Performance Analysis
- **Scaling with Input Size:** Execution time scales linearly ( $O(W \times H)$ ) as the number of pixels increases from 100 to 1,000,000.
- **x86 Uses Registers, C Uses The Stack:** This causes it to need to have multiple memory reads in an iteration
- **Release Mode does Optimizations:** Debug mode doesn't do any optimizations, while release mode does some low level optimizations to the code depending ond the compiler. 
## Performance Analysis
- **Scaling with Input Size:** Execution time scales linearly ( $O(W \times H)$ ) as the number of pixels increases from 100 to 1,000,000.
- **Register-Only Execution vs. Stack & Function Overhead:** The x86-64 assembly kernel keeps loop counters, pointers, and constants (`255.0`, `0.5`) pinned in CPU registers (`rax`, `rcx`, `rdx`, `xmm1`, `xmm2`) and rounds inline using `addsd` and `cvttsd2si`. In contrast, the C 
---

## Screenshots

### Program Output & Correctness Check (Debug Mode)
![Debug Output](debug_screenshot.png)

### Program Output & Correctness Check (Release Mode)
![Release Output](release_screenshot.png)

---

## Demo Video
* **Video Walkthrough (5–10 mins):** [Insert Link to Video (YouTube / Google Drive / OneDrive)]

