#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main() {
    int fd;
    int choice;
    char *fifo_path = "query";

    
    mkfifo(fifo_path, 0666);

   while (1){
    printf("-----------------------------------\n");
    printf("    Aegis Dashboard        \n");
    printf("-----------------------------------\n");
    printf("1. View System Status \n");
    printf("2. View Decrypted Logs\n");
    printf("3. Exit Dashboard\n");
    printf("-----------------------------------\n");
    printf("Enter Selection: ");
    
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input. Exiting.\n");
        return 1;
    }

    if (choice == 3) {
        printf("Exiting Dashboard.\n");
        return 0;
    }

    if (choice < 1 || choice > 2) {
        printf("Invalid code. Please use 1 or 2.\n");
        return 1;
    }

    printf("using named pipe for communication with the system\n");


    fd = open(fifo_path, O_WRONLY);
    
    if (fd == -1) {
        perror("Error: Could not open the Aegis system");
        return 1;
    }

    // Send the code to the Aegis System
    write(fd, &choice, sizeof(int));
    printf("Request code %d sent successfully!\n", choice);
}

    close(fd);
    return 0;
}