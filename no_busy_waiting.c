#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

typedef struct {
    atomic_int value;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
    atomic_int waiting_count;
} no_busy_semaphore_t;

void no_busy_sem_init(no_busy_semaphore_t *sem, int value) {
    atomic_store(&sem->value, value);
    atomic_store(&sem->waiting_count, 0);
    pthread_mutex_init(&sem->mutex, NULL);
    pthread_cond_init(&sem->condition, NULL);
}

void no_busy_sem_wait(no_busy_semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    atomic_fetch_add(&sem->waiting_count, 1);
    
    while (atomic_load(&sem->value) <= 0) {
        pthread_cond_wait(&sem->condition, &sem->mutex);
    }
    
    atomic_fetch_sub(&sem->value, 1);
    atomic_fetch_sub(&sem->waiting_count, 1);
    pthread_mutex_unlock(&sem->mutex);
}

void no_busy_sem_signal(no_busy_semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    atomic_fetch_add(&sem->value, 1);
    
    if (atomic_load(&sem->waiting_count) > 0) {
        pthread_cond_signal(&sem->condition);
    }
    
    pthread_mutex_unlock(&sem->mutex);
}

void no_busy_sem_destroy(no_busy_semaphore_t *sem) {
    pthread_mutex_destroy(&sem->mutex);
    pthread_cond_destroy(&sem->condition);
}

no_busy_semaphore_t sem;
int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 5; i++) {
        printf("Process %d waiting for semaphore\n", process_id);
        no_busy_sem_wait(&sem);
        
        printf("Process %d acquired semaphore (value: %d, waiting: %d)\n", 
               process_id, atomic_load(&sem->value), atomic_load(&sem->waiting_count));
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        no_busy_sem_signal(&sem);
        printf("Process %d released semaphore (value: %d, waiting: %d)\n", 
               process_id, atomic_load(&sem->value), atomic_load(&sem->waiting_count));
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t threads[4];
    int ids[4];
    
    no_busy_sem_init(&sem, 2);
    
    for (int i = 0; i < 4; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, process_function, &ids[i]);
    }
    
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }
    
    no_busy_sem_destroy(&sem);
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
