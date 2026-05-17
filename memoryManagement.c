#include<sys/mman.h>
#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
int main(){
int fd=open("test.txt",O_RDWR);
char *map=mmap(NULL,20,PROT_READ|PROT_WRITE,MAP_SHARED,fd,0);
map[0]='A';
msync(map,20,MS_SYNC);
munmap(map,20);
}