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
    const char* file = "data.tmp";

    
    sem_t* semGrand = sem_open("/semGrand", O_CREAT, 0644, 0);
    sem_t* semChild = sem_open("/semChild", O_CREAT, 0644, 0);

    pid_t p1 = fork();

    if (p1 == 0) { 
        pid_t p2 = fork();

        if (p2 == 0) { //for the grandchild
            FILE* f = fopen(file, "w");
            if (f) {
                fprintf(f, "INIT ");
                fclose(f);
                printf("Grandchild: File initialized.\n");
            }
            sem_post(semGrand); 
            exit(0);

        } else { 
            sem_wait(semGrand); //ensure that it goes first
           
            FILE* f = fopen(file, "a");
            if (f) {
                fprintf(f, "PROCESSED");
                fclose(f);
                printf("Child 1: Data processed.\n");
            }

            sem_post(semChild);
            exit(0);
        }

    } else { 
        sem_wait(semChild); 

        FILE* f = fopen(file, "r");
        if (f) {
            char buffer[50];
            fgets(buffer, 50, f);
            printf("Parent: Final Content -> %s\n", buffer);
            fclose(f);
        }

        sem_close(semGrand);
        sem_close(semChild);
        sem_unlink("/semGrand");
        sem_unlink("/semChild");
        
        unlink(file);
    }

    return 0;
}