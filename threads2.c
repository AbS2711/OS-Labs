#include <stdio.h>
#include <pthread.h>

int sum = 0; 

void* perform_summation(void* arg) {
    int limit = *(int*)arg; 
    sum = 0; 

    for (int i = 0; i <= limit; i++) {
        sum += i;
    }

    return NULL;
}

int main() {
    int N;
    pthread_t id;

    printf("Enter a number (N): ");
    scanf("%d", &N);   
    pthread_create(&id, NULL, perform_summation, &N);
    pthread_join(id, NULL);

    printf("The summation of integers from 0 to %d is: %d\n", N, sum);

    return 0;
}
