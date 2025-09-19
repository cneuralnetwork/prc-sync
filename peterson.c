#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

int turn;
int interested[2];

void enter_region(int process) {
    int other = 1 - process;
    interested[process] = 1;
    turn = process;
    while (turn == process && interested[other]);
}

void leave_region(int process) {
    interested[process] = 0;
}

int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        enter_region(process_id);
        
        printf("Process %d in critical section\n", process_id);
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        leave_region(process_id);
        printf("Process %d left critical section\n", process_id);
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    int id1 = 0, id2 = 1;
    
    interested[0] = 0;
    interested[1] = 1;
    turn = 0;
    
    pthread_create(&thread1, NULL, process_function, &id1);
    pthread_create(&thread2, NULL, process_function, &id2);
    
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
