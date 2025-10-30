#include <stdio.h>
#include <math.h>
#include <omp.h>

#define N 1000000

int main() {
    double data[N];
    for(int i=0;i<N;i++) data[i] = i%100;  // dummy data

    double sum = 0.0, mean, sq_sum = 0.0, stddev;

    #pragma omp parallel for reduction(+:sum)
    for(int i=0;i<N;i++)
        sum += data[i];

    mean = sum / N;

    #pragma omp parallel for reduction(+:sq_sum)
    for(int i=0;i<N;i++)
        sq_sum += (data[i] - mean) * (data[i] - mean);

    stddev = sqrt(sq_sum / N);

    printf("Mean = %f, StdDev = %f\n", mean, stddev);
    return 0;
}