#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
int main(){
int fd=open("dupexampletext.txt",O_WRONLY|O_CREAT|O_TRUNC,0644);
int copyfd= dup(fd);
write(fd,"Hello using Original fd\n",24);
write(copyfd,"Hello using duplicated fd\n",27);
close(fd);
close(copyfd);
return 0;
}