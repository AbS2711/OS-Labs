#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <string>
using namespace std;

int main() {
    
    sem_t *sem = sem_open("/sem", O_CREAT, 0644, 1);
    sem_t *s1 = sem_open("/s1", O_CREAT, 0644, 0);
    sem_t *s2 = sem_open("/s2", O_CREAT, 0644, 0);

    const string filename = "data.txt";

    if (fork() == 0) {
        sem_wait(sem);
        
       ifstream reader(filename);
       string line;
       int sum = 0;
       while (getline(reader, line)) {
            if (!line.empty()) {
                sum += stoi(line); 
            }
            
        }
        reader.close();
        ofstream writer(filename, ios::app);
        writer << endl << sum;
        writer.close();
        
        cout << "Process 1 has read the file and appended the sum to it  "  << endl;
        
        sem_post(sem);
        sem_post(s1); 
        exit(0);
    }

    if (fork() == 0) {
        sem_wait(s1); 
        sem_wait(sem);
        
        ifstream reader(filename);
        int val, count = 0;
        while (reader >> val) {
            count++;
        }
        reader.close();
        ofstream writer(filename, ios::app);
        writer << endl << count;
        writer.close();

        cout << "process P2 has counted the integers are appended to file. The count is:  " << count << endl;
        
        sem_post(sem);
        sem_post(s2); 
        exit(0);
    }

    
    if (fork() == 0) {
        sem_wait(s2); 
        sem_wait(sem);
        
        ifstream reader(filename);
        vector<int> results;
        int val;
        while (reader >> val) {
            results.push_back(val);
        }
        reader.close();

        if (results.size() >= 2) {
            int countVal = results[results.size()-1];
            int sumVal = results[results.size()-2]; 
            
            // Note: countVal includes the sum added by P1, so we use countVal-1
            double avg = double(sumVal) / (countVal );
            cout << " Final Average: " << avg << endl;
        }
        
        sem_post(sem);
        exit(0);
    }

    for(int i = 0; i < 3; i++) wait(NULL);
    sem_close(sem);
    sem_close(s1);
    sem_close(s2);
    sem_unlink("/sem");
    sem_unlink("/s1");
    sem_unlink("/s2");

    return 0;
}