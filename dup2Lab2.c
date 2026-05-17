
#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
int main(){
int fd=open("dup2exampletext.txt",O_WRONLY|O_CREAT|O_TRUNC, 0644);
dup2(fd,1);
printf("This line will goes into dup2example.txt\n");
printf("dup2 change the output destination\n");
close(fd);
return 0;
}