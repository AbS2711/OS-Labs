#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>


sem_t boothSem; 
sem_t logSem;
int coronaPatient = 0;

void* vaccinate(void* arg) {
    int id = (int)arg;

    sem_wait(&boothSem); 
    printf("Patient %d is entering the booth for analysis\n", id);

    sleep(1); 
    int infected = rand() % 2; 
    char* status;

    if (infected == 1) {
        status = "Infected";
    } else {
        status = "Not Infected";
    }

    sem_wait(&logSem); 
    pthread_t threadID = pthread_self();
    
    FILE* logFile = fopen("VaccineLog.txt", "a");
    if (logFile) {
        // We append the patient number (id) and the Thread ID (%lu)
        fprintf(logFile, "Patient No: %d | Thread ID: %lu | Status: %s\n", 
                id, (unsigned long)threadID, status);
        fclose(logFile);
    }

    if (infected) {
        coronaPatient++;
    }
    
    printf("Patient %d (thread id is  %lu) logged as %s.\n", id, (unsigned long)threadID, status);
    sem_post(&logSem); 

    sem_post(&boothSem); 
    pthread_exit(NULL);
}

int main() {
    int N = 10;
    pthread_t patients[N];
    srand(time(NULL));

    
    sem_init(&boothSem, 0, 3);
    
    sem_init(&logSem, 0, 1);


    FILE* f = fopen("VaccineLog.txt", "w");
    fclose(f);

    for (int i = 0; i < N; i++) {
        pthread_create(&patients[i], NULL, vaccinate, (void*)(int)(i+1));
    }

    for (int i = 0; i < N; i++) {
        pthread_join(patients[i], NULL);
    }

    printf("\nFinal Count of Infected Patients: %d\n", coronaPatient);

    sem_destroy(&boothSem);
    sem_destroy(&logSem);

    return 0;
}