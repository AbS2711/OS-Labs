#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include <string.h>
#include<sys/wait.h>
#include<sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
int main()
{
  char *msg = "Greetings from the writer!";
  printf("To pipe: %s\n", msg);
  char *fifo_name = "myfirstpipe";
  
  //create FIFO
  mkfifo(fifo_name, 0666);
  int fd = open(fifo_name, O_WRONLY); //write-only
  write(fd, msg, strlen(msg));
  close(fd);
  return 0;
}
