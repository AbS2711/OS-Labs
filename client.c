#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>    
#include <unistd.h>   
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>

int main(int argc, char* argv[]) {
    key_t key = ftok("shmfile", 65); // Generate unique key
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT); // Create shared memory

    char *str = (char*) shmat(shmid, NULL, 0); // Attach to shared memory

    int fd = open (argv[1], O_RDONLY);
    char buffer[1024];
    int n = read (fd, buffer, 1023);
    if (n>0){
        buffer[n] = '\0'; 
        strncpy(str, buffer, 1024);
        printf ("Data has been written]\n");
    }
    close (fd);
    shmdt(str); // Detach shared memory

    return 0;
}