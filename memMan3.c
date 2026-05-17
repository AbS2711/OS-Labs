#include <sys/mman.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <pthread.h>
#include <ctype.h>
void* replace(void* arg){
    char* map = (char*)arg;
    for (int i = 0; i< 50; i++){
        if (isdigit(map[i])){
            map[i] = ' ';
        }
    }
    return NULL;
}
int main (int argc, char* argv[]){
    pthread_t t1, t2;
    int fd = open(argv[1], O_RDWR);
    if (fd == -1) {
        perror("Error opening file for writing");
        return 1;
    }

    struct stat st;
    fstat(fd, &st);
    

    char *map = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }
    
    pthread_create (&t1, NULL, &replace, (void*)map );
    pthread_create (&t2, NULL, &replace, (void*)map+50 );

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);
    
    return 0;

    
}