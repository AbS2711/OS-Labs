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
        sem_t sem[4]; //one semaphore for each writer
	int total_sum[2];
	int total_count[2];
	float average;
};
 
int main()
{
	//int fd = open("Numbers_1.txt", O_RDONLY);
	FILE *fp = fopen("Numbers_1.txt", "r");
	
	if (fp == NULL) 
	{
            perror("can't open Numbers_1.txt\n");
            exit(1);
        }
	
	int number = 0;
	int count = 0;
	int sum = 0;
	
	while((fscanf(fp, "%d", &number)) == 1) //read integers
	{
  		sum += number;
  		count++; 	
  	}
  	
  	
        fclose(fp);
  	printf("P1 calculated sum = %d, count = %d\n", sum, count);
  	fflush(stdout);
  	
        //shared memory
        key_t key = ftok("shmfile", 65);
  	int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
  	
  	struct result* data = (struct result*) shmat(shmid, NULL, 0);
  	
  	//initialize semaphore
  	sem_init(&data->sem[0], 1, 0);
  	sem_init(&data->sem[1], 1, 0);
  	sem_init(&data->sem[2], 1, 0);
  	sem_init(&data->sem[3], 1, 0);
  	
  	data->total_sum[0] = sum;
  	data->total_count[0] = count;
  	
  	printf("--P1 done writing--\n");
        sem_post(&data->sem[0]);
        
        printf("P1 waiting for server to send average...\n");
        
        sem_wait(&data->sem[2]);
        
        printf("P1 received average: %.2f\n", data->average);
        
        printf("P1 terminating  bye...\n");

        //sleep(2);

        //sem_destroy(&data->sem);
        shmdt(data);
        //shmctl(shmid, IPC_RMID, NULL); 
  
  	return 0;
}
  	
