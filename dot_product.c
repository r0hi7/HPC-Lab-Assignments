#include <stdio.h>
#include <omp.h>

#define N 100000

int main() {
    double a[N], b[N];
    double dot = 0.0;

    // Initialize vectors
    for (int i = 0; i < N; ++i) {
        a[i] = 1.0; // or any value
        b[i] = 2.0;
    }

    // Parallel dot product with reduction
    #pragma omp parallel for reduction(+:dot)
    for (int i = 0; i < N; ++i) {
        dot += a[i] * b[i];
    }

    printf("Dot product = %f\n", dot);
    return 0;
}
