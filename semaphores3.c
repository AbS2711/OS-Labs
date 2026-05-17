#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<pthread.h>
#include<string.h>
#include<sys/stat.h>
#include<fcntl.h>
#include <semaphore.h>
sem_t *sem_array[5];

void* philosopher(void* num);

void* philosopher(void* num){
    int id = *(int*)num;
    int left = id % 5; //left chopstick
    int right = (id + 1) % 5; //right chopstick
    while(1){
        printf("Philosopher %d is thinking\n", id);
        sleep(1);
        printf("Philosopher %d is hungry\n", id);
        // Break deadlock: philosopher 4 takes right fork first
        if(id == 4) {
            sem_wait(sem_array[right]);
            sem_wait(sem_array[left]);
        } else {
            sem_wait(sem_array[left]);
            sem_wait(sem_array[right]);
        }
        printf("Philosopher %d is eating\n", id);
        sleep(1);
        sem_post(sem_array[left]);
        sem_post(sem_array[right]);
    }
}
int main (){
    //implementing dining philosopher's problem
    int num_philosophers = 5;
    int num1 = 0, num2 = 1, num3 = 2, num4 = 3, num5 = 4;
    sem_array[0] = sem_open("/s0", O_CREAT, 0644, 1);
    sem_array[1] = sem_open("/s1", O_CREAT, 0644, 1);
    sem_array[2] = sem_open("/s2", O_CREAT, 0644, 1);
    sem_array[3] = sem_open("/s3", O_CREAT, 0644, 1);
    sem_array[4] = sem_open("/s4", O_CREAT, 0644, 1);
    pthread_t p1, p2, p3, p4, p5;
    pthread_create(&p1, NULL, philosopher, (void *)&num1);
    pthread_create(&p2, NULL, philosopher, (void *)&num2);
    pthread_create(&p3, NULL, philosopher, (void *)&num3);
    pthread_create(&p4, NULL, philosopher, (void *)&num4);
    pthread_create(&p5, NULL, philosopher, (void *)&num5);
//5 semaohore have been created 
    pthread_join(p1, NULL);
    pthread_join(p2, NULL);
    pthread_join(p3, NULL);
    pthread_join(p4, NULL);
    pthread_join(p5, NULL);
    
    sem_unlink("/s0");
    sem_unlink("/s1");
    sem_unlink("/s2");
    sem_unlink("/s3");
    sem_unlink("/s4");

    printf("Dining philosophers problem has been executed successfully\n");
    return 0;



}