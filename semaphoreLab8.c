#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
#include<sys/stat.h>
#include<fcntl.h>
#include <semaphore.h>

sem_t sem_a, sem_b, sem_c;

void* f1(void *arg)
{
    while(1) {
        for(int i = 0; i < 3; i++) {
            sem_wait(&sem_a);
            printf("a");
            fflush(stdout);
            sleep(1);
        }
        sem_post(&sem_c);
    }
    pthread_exit(0);
}

void* f2(void *arg)
{
    while(1) {
        sem_wait(&sem_b);
        printf("b");
        fflush(stdout);
        sleep(1);
        sem_post(&sem_a);
        sem_post(&sem_a);
        sem_post(&sem_a);
    }
    pthread_exit(0);
}

void* f3(void *arg)
{
    while(1) {
        sem_wait(&sem_c);
        printf("c");
        fflush(stdout);
        sleep(1);
        sem_post(&sem_b);
    }
    pthread_exit(0);
}


int main (){
    pthread_t t1, t2, t3;
    sem_init(&sem_a, 0, 3);
    sem_init(&sem_b, 0, 0);
    sem_init(&sem_c, 0, 0);
    
    pthread_create(&t1, NULL, f1, NULL);
    pthread_create(&t2, NULL, f2, NULL);
    pthread_create(&t3, NULL, f3, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

}