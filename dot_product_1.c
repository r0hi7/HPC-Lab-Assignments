#include <stdio.h>
#include <omp.h>

#define N 1000000  // Size of the vectors

int main() {
    double a[N], b[N];
    double dot = 0.0;

    // Initialize vectors
    for (int i = 0; i < N; ++i) {
        a[i] = 1.0;         // Example: fill with 1.0
        b[i] = (double)i;   // Example: fill with 0,1,2,...
    }

    double start_time = omp_get_wtime();

    // Compute dot product in parallel with reduction
    #pragma omp parallel for reduction(+:dot)
    for (int i = 0; i < N; ++i) {
        dot += a[i] * b[i];
    }

    double end_time = omp_get_wtime();

    printf("Dot product = %.2f\n", dot);
    printf("Time taken = %.6f seconds\n", end_time - start_time);

    return 0;
}
