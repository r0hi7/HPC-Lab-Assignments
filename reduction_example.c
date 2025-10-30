#include <stdio.h>
#include <omp.h>

int main() {
    const int N = 10;
    int a[N];
    int sum = 0;

    // Initialize array
    for (int i = 0; i < N; i++) {
        a[i] = i + 1;  // 1, 2, 3, ..., 10
    }

    #pragma omp parallel for default(none) shared(a) reduction(+:sum)
    for (int i = 0; i < N; i++) {
        sum += a[i];
    }

    printf("Sum = %d\n", sum);
    return 0;
}
