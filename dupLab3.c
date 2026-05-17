#include <stdio.h>
#include <ctype.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd = open("original.txt", O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }

    int fd_dup = dup(fd);
    if (fd_dup == -1) { perror("dup"); close(fd); return 1; }

    char buffer[1024];
    int n = read(fd_dup, buffer, sizeof(buffer) - 1);
    if (n == -1) { perror("read"); close(fd); close(fd_dup); return 1; }
    buffer[n] = '\0';

    close(fd);
    close(fd_dup);

    
    for (int i = 0; i < n; i++)
        buffer[i] = tolower(buffer[i]);

    int fd_write = open("original.txt", O_WRONLY | O_TRUNC);
    if (fd_write == -1) { perror("open write"); return 1; }

    if (write(fd_write, buffer, n) == -1) { perror("write"); }

    close(fd_write);
    printf("Done! File updated to lowercase.\n");
    return 0;
}