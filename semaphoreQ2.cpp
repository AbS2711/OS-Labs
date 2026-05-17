#include <iostream>
#include <fstream>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>

using namespace std;

int main(int argc, char* argv[]) {
       
    int bufferSize = 20;
    int memSize = bufferSize + 1; 

    
    key_t key = ftok("shmfile", 65); 
    int shmid = shmget(key, memSize, 0666 | IPC_CREAT);
    char* sharedMem = (char*) shmat(shmid, NULL,  0);

    sem_t* prod = sem_open("/prod", O_CREAT, 0644, 1);
    sem_t* cons = sem_open("/cons", O_CREAT, 0644, 0);

    ifstream file(argv[1]);
    if (!file) {
        cerr << "Source file could not be opened" << endl;
        return 1;
    }

    char localBuffer[21]; //to read the characters
    
    
    while (file.read(localBuffer, bufferSize)) {
        sem_wait(prod); 
        
        
        memcpy(sharedMem, localBuffer, bufferSize);
        cout << "20 characters have been written to shared memory" << endl;
        
        sem_post(cons); 
    }

    
    sem_wait(prod);
    sharedMem[0] = '$';
    sem_post(cons);

    shmdt(sharedMem);
    sem_close(prod);
    sem_close(cons);
    sem_unlink("/prod"); 
    sem_unlink("/cons");
    return 0;
}