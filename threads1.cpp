#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/syscall.h>

// Function that the thread will execute
void* thread_worker(void* arg) {
    int thread_num = *(int*)arg;
    
    // Get Process ID
    pid_t pid = getpid();
    
    // Get System Thread ID (Linux specific)
    long tid = syscall(SYS_gettid);

    printf("[Thread %d] Process ID: %d | System Thread ID: %ld\n", 
           thread_num, pid, tid);

    // Free the dynamically allocated memory for the argument
    free(arg);
    return NULL;
}

int main() {
    int n;
    printf("Enter the number of threads (N): ");
    if (scanf("%d", &n) != 1) return 1;

    pthread_t threads[n];

    for (int i = 0; i < n; i++) {
        // Allocate memory for the thread index to avoid race conditions
        int* arg = malloc(sizeof(*arg));
        *arg = i;

        if (pthread_create(&threads[i], NULL, thread_worker, arg) != 0) {
            perror("Failed to create thread");
            return 1;
        }
    }

    // Join threads to ensure main waits for them to finish
    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished execution.\n");
    return 0;
}
