#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
#include<sys/stat.h>
#include<fcntl.h>
#include<semaphore.h>
#include<time.h>

#define BUFFER_SIZE 100
#define MAX_ITEMS 100

int buffer[BUFFER_SIZE];
int bufferIndex = 0;
int sum = 0;

sem_t empty;   // Semaphore for empty slots
sem_t full;    // Semaphore for full slots
sem_t mutex;   // Mutex for critical section

void writeOutput(const char *prefix, int value) {
    char digitBuffer[20];
    int len = 0;
    
    // Write prefix (e.g., "Number " or "Sum ")
    write(1, prefix, strlen(prefix));
    
    // Convert integer to string
    if (value == 0) {
        write(1, "0", 1);
    } else {
        char digits[20];
        int temp = value;
        int digit_count = 0;
        
        while (temp > 0) {
            digits[digit_count++] = '0' + (temp % 10);
            temp /= 10;
        }
        
        // Write digits in reverse order
        for (int i = digit_count - 1; i >= 0; i--) {
            write(1, &digits[i], 1);
        }
    }
    
    write(1, "\n", 1);
}

void* producer(void *arg) {
    srand(getpid() + time(NULL));
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        // Generate random number between 1 and 6
        int randomNum = (rand() % 6) + 1;
        
        // Wait for empty slot
        sem_wait(&empty);
        
        // Critical section
        sem_wait(&mutex);
        buffer[bufferIndex] = randomNum;
        bufferIndex = (bufferIndex + 1) % BUFFER_SIZE;
        sem_post(&mutex);
        
        // Signal that buffer has items
        sem_post(&full);
        
        // Output the number
        writeOutput("Number ", randomNum);
    }
    
    pthread_exit(NULL);
}

void* consumer(void *arg) {
    int consumerIndex = 0;
    
    for (int i = 0; i < MAX_ITEMS; i++) {
        // Wait for full slot
        sem_wait(&full);
        
        // Critical section
        sem_wait(&mutex);
        int value = buffer[consumerIndex];
        consumerIndex = (consumerIndex + 1) % BUFFER_SIZE;
        sum += value;
        sem_post(&mutex);
        
        // Signal that slot is empty
        sem_post(&empty);
        
        // Output the sum
        writeOutput("Sum ", sum);
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t producerThread, consumerThread;
    
    // Initialize semaphores
    sem_init(&empty, 0, BUFFER_SIZE);   // Buffer starts empty (100 empty slots)
    sem_init(&full, 0, 0);              // No full slots initially
    sem_init(&mutex, 0, 1);             // Mutex starts unlocked
    
    // Create producer and consumer threads
    pthread_create(&producerThread, NULL, producer, NULL);
    pthread_create(&consumerThread, NULL, consumer, NULL);
    
    // Wait for both threads to complete
    pthread_join(producerThread, NULL);
    pthread_join(consumerThread, NULL);
    
    // Destroy semaphores
    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);
    
    return 0;
}
