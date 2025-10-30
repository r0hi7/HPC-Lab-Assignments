#include <stdio.h>
#include <omp.h>

int main() {
    const int N = 1000000;
    int hits = 0;

    #pragma omp parallel shared(hits)
    {
        #pragma omp for
        for (int i = 0; i < N; i++) {
            if (i % 2 == 0) {
                #pragma omp critical
                {
                    hits++;
                }
            }
        }
    }

    printf("Total hits: %d\n", hits);
    return 0;
}
