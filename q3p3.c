#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<semaphore.h>
#include<fcntl.h>
#include<pthread.h>
#include<time.h>
#include<sys/wait.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<string.h>

struct result
{
        sem_t sem[4];
	int total_sum[2];
	int total_count[2];
	float average;
};

int main()
{
  	//shared memory
  	key_t key = ftok("shmfile", 65);
  	int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
  
  	struct result* data = (struct result*) shmat(shmid, NULL, 0);
  	
  	printf("--Server waiting for P1, P2--\n");

        sem_wait(&data->sem[0]);
        sem_wait(&data->sem[1]);
  	
  	printf("--Server calculating average--\n");
  	
  	int final_sum = data->total_sum[0] + data->total_sum[1];
  	int final_count = data->total_count[0] + data->total_count[1];
  	float final_average = (float) final_sum /final_count;
  	
  	printf("Server displaying average = %.2f\n", final_average);
  	fflush(stdout);
  	
  	data->average = final_average;
  	
  	sem_post(&data->sem[2]);
  	sem_post(&data->sem[3]);

  	shmdt(data);
  
  	return 0;
}
