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

    
    printf("Waiting for message\n");

    while (1) {

        while (*flag == 0);//to wait if there is no data added yet
        printf("\nConsumer received: \"%s\"\n", message);
        *flag = 0;
    }

    shmdt(shared_mem);
    return 0;
}