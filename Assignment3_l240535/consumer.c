#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/stat.h>
#include <semaphore.h>
#include <pthread.h>
#include <sys/shm.h>
#include <sys/ipc.h>

int runningTotal = 0;
int fd;
sem_t *full, *empty, *mutex;//mutex is to ensure that both threads dont try to access the code at once

void* consumer_thread(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < 25; i++) { // Each thread reads 25 to total 50
        int receivedNum;

        sem_wait(full); // Wait until there's data in the pipe
        read(fd, &receivedNum, sizeof(int));
        
        // Critical Section for Running Total
        sem_wait(mutex); 
        runningTotal += receivedNum;
        printf("Thread %d: Read %d | Running Total: %d\n", id, receivedNum, runningTotal);
        sem_post(mutex);

        sem_post(empty); // Signal that a slot is now free
    }
    return NULL;
}

int main() {
    const char* fifoName = "myfifo";
    fd = open(fifoName, O_RDONLY);

    empty = sem_open("/sem_empty", 0);
    full = sem_open("/sem_full", 0);
    mutex = sem_open("/sem_total", O_CREAT, 0644, 1);

    pthread_t t1, t2;
    int id1 = 1, id2 = 2;

    pthread_create(&t1, NULL, consumer_thread, &id1);
    pthread_create(&t2, NULL, consumer_thread, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("\nFinal Running Total: %d \n", runningTotal);

    // Cleanup
    close(fd);
    sem_close(empty);
    sem_close(full);
    sem_close(mutex);
    sem_unlink("/sem_empty");
    sem_unlink("/sem_full");
    sem_unlink("/sem_total");
    return 0;
}