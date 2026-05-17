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



int is_prime(int n) {
    if (n < 2) return 0;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return 0;
    return 1;
}

int main (){
    int in_fd = open("input.txt", O_RDONLY);
    if (in_fd == -1) { perror("error in opening file"); return 1; }
 
    if (dup2(in_fd, 0) == -1) { perror("error in opening dup2 for read"); return 1; }
    close(in_fd);
 
    int out_fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd == -1) { perror("error in opening write file"); return 1; }
 
    if (dup2(out_fd, 1) == -1) { perror("dup2 stdout"); return 1; }
    close(out_fd);
 

    int start, end;
    if (scanf("%d %d", &start, &end) != 2) {
        fprintf(stderr, "Error: invalid input format\n");
        return 1;
    }
    printf("Prime numbers from %d to %d:\n", start, end);
    for (int i = start; i <= end; i++)
        if (is_prime(i))
            printf("%d\n", i);
 
    return 0;
}