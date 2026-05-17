#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
#include<sys/stat.h>
#include<fcntl.h>
#include <semaphore.h>
#include <time.h>
sem_t full, empty, mutex;
int buf [100];

void* producer (void* arg){

    for (int i = 0; i< 100; i++){
    sem_wait(&empty);
    sem_wait(&mutex);
    buf[i] = rand() % 6 +1;
    sem_post(&mutex);
    sem_post (&full);
    printf ("\nProducer is producing number %d", buf[i]);
    }
    

}

void* consumer (void* arg)
{
    int sum = 0;
    
    for (int i = 0; i< 100; i++){
    sem_wait(&full);
    sem_wait (&mutex);
    sum+= buf[i];
    printf ("\nSum is %d",sum);
    sem_post(&mutex);
    sem_post(&empty);
    
    }
    


}

int main (){
pthread_t t1, t2;
sem_init (&full, 0, 0);
sem_init (&empty, 0, 100);
sem_init (&mutex, 0,1);
pthread_create(&t1, NULL, producer, NULL );
pthread_create(&t2, NULL, consumer, NULL );
pthread_join (t1, NULL);
pthread_join(t2, NULL);

sem_destroy(&full);
sem_destroy(&empty);
sem_destroy(&mutex);

}