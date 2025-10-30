#include <stdio.h>
#include <omp.h>

int main() {
    const int N = 1000000;
    long long last_square = 0;  // To store the last computed square

    #pragma omp parallel
    {
        long long local_last = 0;  // Thread-local last square

        #pragma omp for
        for (int i = 1; i <= N; i++) {
            long long square = (long long)i * i;
            local_last = square; // This thread keeps its last computed value
        }

        // Combine: keep the largest final value from any thread
        #pragma omp critical
        {
            if (local_last > last_square) {
                last_square = local_last;
            }
        }
    }

    printf("Last square computed: %lld\n", last_square);
    return 0;
}


// gcc -fopenmp last_square.c -o last_square