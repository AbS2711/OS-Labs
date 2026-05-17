    #include <stdio.h>
    #include <pthread.h>
    #include <unistd.h> 


    void* worker(void* param) {
        // Print the Process ID and the unique Thread ID
        printf("Thread Worker is  PID = %d, Thread ID = %lu\n", getpid(), (unsigned long)pthread_self());
        return NULL;
        }
    int main() {
        int N;
        pthread_t id; 

        printf("Numvber of threads ");
        scanf("%d", &N);

        for (int i = 0; i < N; i++) {

            pthread_create(&id, NULL, worker, NULL);
            pthread_join(id, NULL);
        }

        return 0;
    }
    