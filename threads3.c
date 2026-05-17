#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
int fib[100]; 
int n, even_count = 0, odd_count = 0, total_sum = 0;


void* generate_fib(void* arg) {
    printf("[Thread %lu] Generating Fibonacci seqence \n", (unsigned long)pthread_self());
    fib[0] = 0;
    if (n > 1) 
    fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }
    return NULL;
}

void* count_even(void* arg) {
    printf("[Thread %lu] Counting Even nums\n", (unsigned long)pthread_self());
    for (int i = 0; i < n; i++) {
        if (fib[i] % 2 == 0) 
        even_count++;
    }
    return NULL;
}


void* count_odd(void* arg) {
    printf("[Thread %lu] Counting Odd nums\n", (unsigned long)pthread_self());
    for (int i = 0; i < n; i++) {
        if (fib[i] % 2 != 0) 
        odd_count++;
    }
    return NULL;
}

void* calculate_sum(void* arg) {
    printf("[Thread %lu] Calculating Sum \n", (unsigned long)pthread_self());
    for (int i = 0; i < n; i++) {
        total_sum += fib[i];
    }
    return NULL;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <N>\n", argv[0]);
        return 1;
    }
    n = atoi(argv[1]); // Get N from command line
    pthread_t tid;

    pthread_create(&tid, NULL, generate_fib, NULL);
    pthread_join(tid, NULL);

 
    pthread_t t_even, t_odd;
    pthread_create(&t_even, NULL, count_even, NULL);
    pthread_create(&t_odd, NULL, count_odd, NULL);
    pthread_join(t_even, NULL);
    pthread_join(t_odd, NULL);


    pthread_t t_sum;
    pthread_create(&t_sum, NULL, calculate_sum, NULL);
    pthread_join(t_sum, NULL);

    printf("\n--- Results for n numbers are  = %d ---\n", n);
    printf("Even Count: %d\n", even_count);
    printf("Odd Count: %d\n", odd_count);
    printf("Total Sum: %d\n", total_sum);

    return 0;
}
