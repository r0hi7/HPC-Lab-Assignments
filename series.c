// Write a c program that prints series of 2 and 4 and make sure both are executed by different threads

#include<stdio.h>
#include<omp.h>

#define N 100000 

int main()
{
    printf("Series of 2 : ");
    #pragma omp parallel num_threads(2)
    {
        int tid = omp_get_thread_num();

        if(tid == 0)
        {
            printf("Thread %d: Series of 2: ",tid);
            for(int i=1; i<N ; i++)
            {
                printf("%d",i*2);
            }
            printf("\n");
        }
        
        else if(tid == 1)
        {
            printf("Thread %d: Series of 4: ",tid);
            for(int i=1; i<N ; i++)
            {
                printf("%d",i*4);
            }
            printf("\n");
        }
    }
    return 0;
}