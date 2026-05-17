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
  char *fifo_name = "myfirstpipe";
  char buffer[100] = {'\0'};
  
  int fd = open(fifo_name, O_RDONLY); //read-only
  read(fd, buffer, 100);
  close(fd);
  
  printf("From pipe: %s\n",buffer);
  return 0;
}
