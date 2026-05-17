#include <sys/mman.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>

void replaceWordInFile(const char *fileName, const char *wordToReplace, const char *replacementWord) {
    int fd = open(fileName, O_RDWR);
    if (fd == -1) {
        perror("Error opening file for writing");
        return;
    }

    struct stat st;
    fstat(fd, &st);
    

    char *map = mmap(NULL, st.st_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return;
    }


    for (off_t i = 0; i < st.st_size - strlen(wordToReplace); i++) {
        if (strncmp(&map[i], wordToReplace, strlen(wordToReplace)) == 0) {
            memcpy(&map[i], replacementWord, strlen(replacementWord));
        }
    }

    // Cleanup
    if (msync(map, st.st_size, MS_SYNC) == -1) {
        perror("Could not sync to disk");
    }
    munmap(map, st.st_size);
    close(fd);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    replaceWordInFile(argv[1], "newWord1", "newWord2");
    return 0;
}
