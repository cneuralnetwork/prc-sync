#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

typedef struct {
    atomic_bool available;
} mutex_t;

void mutex_init(mutex_t *mutex) {
    atomic_store(&mutex->available, 1);
}

void acquire(mutex_t *mutex) {
    while (!atomic_exchange(&mutex->available, 0));
}

void release(mutex_t *mutex) {
    atomic_store(&mutex->available, 1);
}

mutex_t mutex;
int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        acquire(&mutex);
        
        printf("Process %d in critical section\n", process_id);
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        release(&mutex);
        printf("Process %d left critical section\n", process_id);
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    int id1 = 0, id2 = 1;
    
    mutex_init(&mutex);
    
    pthread_create(&thread1, NULL, process_function, &id1);
    pthread_create(&thread2, NULL, process_function, &id2);
    
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
