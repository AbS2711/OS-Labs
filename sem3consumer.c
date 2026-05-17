#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>

int main() {
     
    FILE *f = fopen("file2.txt", "r");

    int val, sum1 = 0, count1 = 0;
    while(fscanf(f, "%d", &val) != EOF) {
        sum1 += val;
        count1++;
    }
    fclose(f);

    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, 1024, 0666);
    int *shm = (int*) shmat(shmid, NULL, 0);

    sem_t *mutex = sem_open("/sem_mutex", 0);
    sem_t *ready = sem_open("/sem_ready", 0);
    sem_t *done  = sem_open("/sem_done", 0);

    sem_wait(mutex);
    int idx = shm[4]; 
    shm[4]++;
    shm[idx] = sum1;      
    shm[idx + 2] = count1;
    sem_post(mutex);

    sem_post(ready); 
    sem_wait(done);  

    float *avg_ptr = (float*)&shm[5];
    printf("P2 (Index %d): Sum=%d, Count=%d, Total Avg=%.2f\n", idx, sum1, count1, *avg_ptr);

    shmdt(shm);
    return 0;
}