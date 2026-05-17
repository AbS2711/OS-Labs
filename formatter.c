#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Header {
    int timestamp;
    int data_size;
};



int main (int argc, char* argv[]){


    int code = atoi(argv[1]);
    FILE *file = fopen("vaultDB", "rb");


    if (!file) {
        printf("Error: vaultDB not found\n");
        return 1;
    }

    struct Header head;
    fread(&head, sizeof(struct Header), 1, file);

    int caeserData[100];
    int size = fread(caeserData, sizeof(int), 100, file);
    //it returns how much of the operation was done, takes the array as input, size of integer, total size and the binary file to read

while (1){
    if (code == 1){
        int time = head.timestamp;
        printf ("\n--------------------------------------");
        printf("\n Aegis System report is as follows:");
        printf("\nLast Vault Update: %d ", time);
        printf("Total Data Size(in bytes) %d:", head.data_size);
        printf ("\n--------------------------------------");
    }
    else if (code ==2 ){
        printf("\nStarting Debugging of data\n");

        for (int i = 0; i< 100; i++){
            printf ("%d ", caeserData[i]-5);
            if ((i + 1) % 10 == 0){
            printf("\n");
            }
        }
        printf("logs have ended");

    }
    fclose(file);
}
}