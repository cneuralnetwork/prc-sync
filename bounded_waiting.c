#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

#define MAX_PROCESSES 3

atomic_bool lock = 0;
atomic_bool waiting[MAX_PROCESSES];
atomic_int key = 0;

int test_and_set(atomic_bool *target) {
    return atomic_exchange(target, 1);
}

void acquire_lock(int process_id) {
    waiting[process_id] = 1;
    key = 1;
    while (waiting[process_id] && key == 1) {
        key = test_and_set(&lock);
    }
    waiting[process_id] = 0;
}

void release_lock(int process_id) {
    int j = (process_id + 1) % MAX_PROCESSES;
    while ((j != process_id) && !waiting[j]) {
        j = (j + 1) % MAX_PROCESSES;
    }
    if (j == process_id) {
        atomic_store(&lock, 0);
    } else {
        waiting[j] = 0;
    }
}

int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        acquire_lock(process_id);
        
        printf("Process %d in critical section\n", process_id);
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        release_lock(process_id);
        printf("Process %d left critical section\n", process_id);
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_PROCESSES];
    int ids[MAX_PROCESSES];
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        waiting[i] = 0;
        ids[i] = i;
    }
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        pthread_create(&threads[i], NULL, process_function, &ids[i]);
    }
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
