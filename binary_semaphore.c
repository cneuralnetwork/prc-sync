#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

typedef struct {
    atomic_bool value;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} binary_semaphore_t;

void binary_sem_init(binary_semaphore_t *sem, int initial_value) {
    atomic_store(&sem->value, initial_value);
    pthread_mutex_init(&sem->mutex, NULL);
    pthread_cond_init(&sem->condition, NULL);
}

void binary_sem_wait(binary_semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    while (!atomic_load(&sem->value)) {
        pthread_cond_wait(&sem->condition, &sem->mutex);
    }
    atomic_store(&sem->value, 0);
    pthread_mutex_unlock(&sem->mutex);
}

void binary_sem_signal(binary_semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    atomic_store(&sem->value, 1);
    pthread_cond_signal(&sem->condition);
    pthread_mutex_unlock(&sem->mutex);
}

void binary_sem_destroy(binary_semaphore_t *sem) {
    pthread_mutex_destroy(&sem->mutex);
    pthread_cond_destroy(&sem->condition);
}

binary_semaphore_t sem;
int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        binary_sem_wait(&sem);
        
        printf("Process %d in critical section\n", process_id);
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        binary_sem_signal(&sem);
        printf("Process %d left critical section\n", process_id);
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t thread1, thread2;
    int id1 = 0, id2 = 1;
    
    binary_sem_init(&sem, 1);
    
    pthread_create(&thread1, NULL, process_function, &id1);
    pthread_create(&thread2, NULL, process_function, &id2);
    
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    
    binary_sem_destroy(&sem);
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
