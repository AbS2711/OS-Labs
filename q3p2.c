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
	//int fd2 = open("Numbers_2.txt", O_RDONLY);
	FILE *fp2 = fopen("Numbers_2.txt", "r");
	
	if (fp2 == NULL) 
	{
            perror("can't open Numbers_2.txt\n");
            exit(1);
        }

	int number = 0;
	int count = 0;
	int sum = 0;
	
	while((fscanf(fp2, "%d", &number)) == 1) //read integers
	{
  		sum += number;
  		count++; 	
  	}
  	
  	fclose(fp2);
  	printf("P2 calculated sum = %d, count = %d\n", sum, count);
  	fflush(stdout);
  
  	//shared memory
  	key_t key = ftok("shmfile", 65);
  	int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
  
  	struct result* data = (struct result*) shmat(shmid, NULL, 0);
  	
  	data->total_sum[1] = sum;
  	data->total_count[1] = count;
  	
  	printf("--P2 done writing--\n");
  	sem_post(&data->sem[1]);
  	
  	printf("P2 waiting for server to send average...\n");
        
        sem_wait(&data->sem[3]);
        
        printf("P2 received average: %.2f\n", data->average);
        
        printf("P2 terminating  bye...\n");
  
  	shmdt(data);
  
  	return 0;
}
