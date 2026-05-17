#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <unistd.h>

int main() {
    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    char *shared_mem = (char*) shmat(shmid, NULL, 0);
    int *flag = (int*) shared_mem;          
    char *message = shared_mem + sizeof(int); 

    *flag = 0; 
   
    while (1) {
        while (*flag == 1);     

        printf("Write some data: ");
        fgets(message, 1020, stdin); // Take input from user
        printf("Data written in Shared Memory: %s\n", message);
        *flag = 1; // Mark as full
    }

    shmdt(shared_mem);
    return 0;
}

int buf [100];

read(pipe1[0], buf, len(buf))

write (pipe1[1], string, 20);