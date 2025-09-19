#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

typedef struct {
    atomic_int value;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} semaphore_t;

void sem_init(semaphore_t *sem, int value) {
    atomic_store(&sem->value, value);
    pthread_mutex_init(&sem->mutex, NULL);
    pthread_cond_init(&sem->condition, NULL);
}

void wait(semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    while (atomic_load(&sem->value) <= 0) {
        pthread_cond_wait(&sem->condition, &sem->mutex);
    }
    atomic_fetch_sub(&sem->value, 1);
    pthread_mutex_unlock(&sem->mutex);
}

void signal(semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    atomic_fetch_add(&sem->value, 1);
    pthread_cond_signal(&sem->condition);
    pthread_mutex_unlock(&sem->mutex);
}

void sem_destroy(semaphore_t *sem) {
    pthread_mutex_destroy(&sem->mutex);
    pthread_cond_destroy(&sem->condition);
}

semaphore_t sem;
int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        wait(&sem);
        
        printf("Process %d in critical section\n", process_id);
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        signal(&sem);
        printf("Process %d left critical section\n", process_id);
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    int id1 = 0, id2 = 1;
    
    sem_init(&sem, 1);
    
    pthread_create(&thread1, NULL, process_function, &id1);
    pthread_create(&thread2, NULL, process_function, &id2);
    
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    
    sem_destroy(&sem);
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
