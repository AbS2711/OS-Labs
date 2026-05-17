#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <ctime>
#include <thread>
#include <vector>
#include <cstdio>
#include <sys/stat.h>
#include <fcntl.h>
using namespace std;

int history[10][10];//makign a global variable
int rowCount = 0;
int colCount = 0; //to keep track of the size of the array
struct Header{
    int timestamp;
    int data_size;
};

void analytics(int startrow,int endrow, int startcol,  int endcol){
    for (int i = startrow; i< endrow; i++ ){
        for (int j = startcol; j< endcol; j++){
            if (history[i][j]>90){
                int sum= 0;
                int count = 0;
                if (i > 0) { sum += history[i-1][j];
                     count++; } // Up
                if (i < 9) { sum += history[i+1][j];
                     count++; } // Down
                if (j > 0) { sum += history[i][j-1];
                     count++; } // Left
                if (j < 9) { sum += history[i][j+1];
                     count++; } // Right

                if (count > 0 ){
                    cout << " replacing the critical peak " << history[i][j] << " with the average of its neighbors"<< endl;
                    history[i][j] = sum/count;
                    cout << "new value is " << history[i][j]<< endl;
                }
            }
        }
    }
}

void printMatrix(){

    cout << "History is as follows:"<< endl;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            cout << history[i][j] << "\t";
        
        }
        cout << endl;
    }
    cout << "--------------------"<< endl;
}


int main (){
    pid_t  child1, child2, CPU, memory, heat, voltage;//create two children
    mkfifo ("query", 0666);
    int parentpipe1[2], parentpipe2[2];
    pipe(parentpipe1);
    pipe(parentpipe2);

    child1 = fork();//for the first child

    if (child1== 0){
        close (parentpipe1[0]);
        close (parentpipe2[0]);
        
        int pipe1[2], pipe2[2];//these are two pipes for grandchildren
        pipe(pipe1);
        pipe(pipe2);
        //child 
        CPU = fork();//creating the first grand child

        if (CPU == 0){
            close(pipe1[0]);//closing the read end
            close (parentpipe1[1]);
            srand(time(0)*getpid());

            for (int i = 0; i< 50; i++){
                int val = rand() % 101;
                cout << "The value generated is: " << val<< endl;
                cout << "Writing this to pipe..." << endl;
                write (pipe1[1], &val, sizeof(int));
                sleep (2);
            }
            close (pipe1[1]);
            exit(0);
        }

        memory = fork();//create the second grand child
        if (memory == 0){
            close(pipe2[0]);//closing the read end
            srand(time(0)*getpid());

            for (int i = 0; i< 50; i++){
                int val = rand() % 101;
                cout << "The value generated is: " << val<< endl;
                cout << "Writing this to pipe..." << endl;
                write (pipe2[1], &val, sizeof(int));
                sleep (2);
            }
            close (pipe2[1]);
            exit(0);
        }
        close(pipe1[1]);
        close (pipe2[1]);
        int cpu, mem;
        for (int i = 0; i< 50; i++){
            read(pipe1[0], &cpu, sizeof(int));
            read(pipe2[0], &mem, sizeof(int));
            
            int avg = (cpu+ mem)/2;
            cout << "writing the average value " << avg << " to the parent process" << endl;
            write (parentpipe1[1], &avg, sizeof(int));

        }
        
        exit(0);//exit the first child 


    }
    else {
        child2 = fork(); //create the second child

        if (child2 == 0){
            close (parentpipe1[0]);
            close (parentpipe2[0]);
            int pipe3[2], pipe4[2];
            pipe (pipe3);
            pipe(pipe4);
            
            heat = fork(); // third grandchild
            if (heat == 0){
                close(pipe3[0]);//closing the read end
                close (parentpipe2[1]);
                srand(time(0)*getpid());

                for (int i = 0; i< 50; i++){
                    int val = rand() % 101;
                    cout << "The value generated is: " << val<< endl;
                    cout << "Writing this to pipe..." << endl;
                    write (pipe3[1], &val, sizeof(int));
                    sleep (2);
            }
                close (pipe3[1]);
                exit(0);

            }
            voltage = fork ();
            if (voltage == 0){
                close (pipe4[0]);
                close (parentpipe2[1]);
                srand(time(0)*getpid());

            for (int i = 0; i< 50; i++){
                int val = rand() % 101;
                cout << "The value generated is: " << val<< endl;
                cout << "Writing this to pipe..." << endl;
                write (pipe4[1], &val, sizeof(int));
                sleep (2);
            }
                close (pipe4[1]);
                exit (0);
            }
            close(pipe3[1]); close(pipe4[1]);
            int h, v;
            for (int i = 0; i< 50; i++){
            read(pipe3[0], &h, sizeof(int));
            read(pipe4[0], &v, sizeof(int));
            
            int avg = (h+ v)/2;
            cout << "writing the average value " << avg << " to the parent process"<< endl;
            write(parentpipe2[1], &avg, sizeof(int));

        }
            
            exit(0);
        }


        if (fork() == 0){
        while (true) {
           int fd = open ("query", O_RDONLY);
           int code;
           if (read(fd, &code, sizeof(int)) > 0) {
                if (fork() == 0) {
                    execl("./formatter", "formatter", to_string(code).c_str(), NULL);//to pass the choice as a command line argument
                    exit(0);
                }
                wait(NULL);
            }
            close(fd);
        }
        exit(0);
    }


        close (parentpipe1[1]);
        close (parentpipe2[1]);
        int avg1, avg2;
        cout << "Analysis Started in the parent block"<< endl;    
           
            // Parent reads from both Child 1 and Child 2
            for (int i = 0; i< 50; i++){
            if (read(parentpipe1[0], &avg1, sizeof(int)) > 0 && read(parentpipe2[0], &avg2, sizeof(int)) > 0) {
                history[rowCount][colCount] = avg1;
                colCount++;
                if (colCount == 10 ){
                    colCount = 0; 
                    rowCount++;
                }
                if (rowCount < 10){
                    history[rowCount][colCount] = avg2;
                    colCount++;
                    if (colCount == 10 ){
                        colCount = 0; 
                        rowCount++;
                    }
                }

                //when the matrix is full
                if (rowCount == 10){
                    printMatrix();
                    cout << "The matrix has been filled with a hundred values, calling threads to clear critical points" << endl;

                    //dividing the matrix into 4 sub parts
                    thread t1(analytics, 0, 5, 0, 5);
                    thread t2(analytics, 0, 5, 5, 10);  
                    thread t3(analytics, 5, 10, 0, 5);  
                    thread t4(analytics, 5, 10, 5, 10); 

                    t1.join();
                    t2.join();
                    t3.join();
                    t4.join();
                    

                    int pipeAB[2], pipeBC[2];
                    pipe(pipeAB);
                    pipe(pipeBC);
                    cout << "Anomalies have been removed, the cleaned matrix is as follows"<< endl;
                    printMatrix();
                  

                    if (fork()== 0){
                        close(pipeAB[1]); close(pipeBC[0]);
                        int buffer[100];
                        read(pipeAB[0], buffer, sizeof(buffer));
                        for(int i = 0; i < 100; i++) {
                            buffer[i] += 5;
                        }
                        write(pipeBC[1], buffer, sizeof(buffer));
        
                        close(pipeAB[0]); close(pipeBC[1]);
                        exit(0);
                    }

                    if (fork () == 0){
                        close(pipeAB[0]); close(pipeAB[1]); close(pipeBC[1]);
                        int encryptedData[100];
                        read(pipeBC[0], encryptedData, sizeof(encryptedData));

                        Header head;
                        head.timestamp = (int)time(0);
                        head.data_size = sizeof(encryptedData);


                        FILE* file = fopen("vaultDB", "wb");
                        if (file) {
                            fwrite(&head, sizeof(Header), 1, file);          
                            fwrite(encryptedData, sizeof(int), 100, file);  
                            fclose(file);
                            cout << "Data successfully inserted in the binary vault.\n";
                        }

                        close (pipeBC[0]);
                        exit (0);
                    }
                    close(pipeAB[0]); close(pipeBC[0]); close(pipeBC[1]);

                    int sendBuff[100];
                    int index = 0;
                    for (int i = 0;  i < 10; i++){
                        for (int j = 0; j< 10; j++){
                            sendBuff[index] = history[i][j];
                            index++;
                        }
                    }
                    write(pipeAB[1], sendBuff, sizeof(sendBuff));
                    close(pipeAB[1]);

                    wait(NULL); 
                    wait(NULL);
                    rowCount = 0;
                    colCount = 0;

                }
                
            }
        }  
    }

}