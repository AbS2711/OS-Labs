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

int main() {
    const char* fifoName = "myfifo";
    mkfifo(fifoName, 0666);

    
    sem_t* empty = sem_open("/sem_empty", O_CREAT, 0644, 10); 
    sem_t* full = sem_open("/sem_full", O_CREAT, 0644, 0);   

    int fd = open(fifoName, O_WRONLY);
    
    for (int i = 0; i < 50; i++) {
        int num = rand() % 100;

        sem_wait(empty); 
        write(fd, &num, sizeof(int));
        printf("Producer: Sent %d\n", num);
        sem_post(full);  

        sleep(0.1); 
    }

    close(fd);
    sem_close(empty);
    sem_close(full);
    return 0;
}