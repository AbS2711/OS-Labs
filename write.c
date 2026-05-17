#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main() {
    key_t key = ftok("shmfile", 65); // Generate unique key
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT); // Create shared memory

    char *str = (char*) shmat(shmid, NULL, 0); // Attach to shared memory

    printf("Write some data: ");
    fgets(str, 1024, stdin); // Take input from user

    printf("Data written in Shared Memory: %s\n", str);

    shmdt(str); // Detach shared memory

    return 0;
}