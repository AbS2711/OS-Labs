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

int main (){
    int bufferSize = 80;//80 bytes of size (20*4)
    key_t key = ftok("shmfile", 65);
    
    int shmid = shmget(key, bufferSize, 0666 | IPC_CREAT);
    int* shm = (int*)shmat(shmid, NULL, 0);

    sem_t* semA = sem_open("/semA", O_CREAT | O_EXCL, 0644, 1);
    sem_t* semB = sem_open("/semB", O_CREAT | O_EXCL, 0644, 0);
    sem_t* semC = sem_open("/semC", O_CREAT | O_EXCL, 0644, 0);

  
    int fd[2];
    if (pipe(fd) == -1) {
        perror("Pipe failed");
        return 1;
    }

   
    if (fork() == 0) {//process A
        FILE* f1 = fopen("Sensor1.txt", "r");
        if (!f1) exit(1);
        for (int i = 0; i < 10; i++) {
            sem_wait(semA);
            fscanf(f1, "%d", &shm[i * 2]); //this is to read the integer from the file
            sem_post(semB); // Hand over to B
        }
        fclose(f1);
        exit(0);
    }

    if (fork() == 0) {//process B
        FILE* f2 = fopen("Sensor2.txt", "r");
        if (!f2) exit(1);
        for (int i = 0; i < 10; i++) {
            sem_wait(semB);
            fscanf(f2, "%d", &shm[i * 2 + 1]);
            if (i == 9) sem_post(semC); 
            else sem_post(semA);        
        }
        fclose(f2);
        exit(0);
    }

    //process C
    if (fork() == 0) {
        sem_wait(semC);
        close(fd[0]); 
        write(fd[1], shm, bufferSize);
        close(fd[1]);
        exit(0);
    }

    
    close(fd[1]); 
    int result[20];
    wait(NULL); wait(NULL); wait(NULL);
    
    read(fd[0], result, bufferSize);
    
    printf("Aggregated Data: ");
    for(int i = 0; i < 20; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");

    shmdt(shm);
    shmctl(shmid, IPC_RMID, NULL);
    sem_close(semA); sem_close(semB); sem_close(semC);
    sem_unlink("/semA"); sem_unlink("/semB"); sem_unlink("/semC");

    return 0;
}
