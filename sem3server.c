#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>

int main() {
    key_t key = ftok("shmfile", 65);

    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    int *shm = (int*) shmat(shmid, NULL, 0);

    sem_t *ready = sem_open("/sem_ready", O_CREAT, 0666, 0);
    sem_t *done  = sem_open("/sem_done",  O_CREAT, 0666, 0);

    shm[4] = 0; 
    printf(" Waiting for processes\n");

    sem_wait(ready);
    sem_wait(ready);

    
    int total_sum = shm[0] + shm[1];
    int total_count = shm[2] + shm[3];
    
    
    float *avg_ptr = (float*)&shm[5];
    *avg_ptr = (float)total_sum / total_count;

    printf("Server: Total Sum: %d, Total Count: %d, Avg: %.2f\n", total_sum, total_count, *avg_ptr);

    sem_post(done);
    sem_post(done);

    shmdt(shm);
    return 0;
}