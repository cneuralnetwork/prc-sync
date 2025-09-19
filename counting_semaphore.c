#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdatomic.h>

typedef struct {
    atomic_int count;
    atomic_int max_count;
    pthread_mutex_t mutex;
    pthread_cond_t condition;
} counting_semaphore_t;

void counting_sem_init(counting_semaphore_t *sem, int initial_count, int max_count) {
    atomic_store(&sem->count, initial_count);
    atomic_store(&sem->max_count, max_count);
    pthread_mutex_init(&sem->mutex, NULL);
    pthread_cond_init(&sem->condition, NULL);
}

void counting_sem_wait(counting_semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    while (atomic_load(&sem->count) <= 0) {
        pthread_cond_wait(&sem->condition, &sem->mutex);
    }
    atomic_fetch_sub(&sem->count, 1);
    pthread_mutex_unlock(&sem->mutex);
}

void counting_sem_signal(counting_semaphore_t *sem) {
    pthread_mutex_lock(&sem->mutex);
    if (atomic_load(&sem->count) < atomic_load(&sem->max_count)) {
        atomic_fetch_add(&sem->count, 1);
        pthread_cond_signal(&sem->condition);
    }
    pthread_mutex_unlock(&sem->mutex);
}

void counting_sem_destroy(counting_semaphore_t *sem) {
    pthread_mutex_destroy(&sem->mutex);
    pthread_cond_destroy(&sem->condition);
}

counting_semaphore_t sem;
int shared_resource = 0;

void* process_function(void* arg) {
    int process_id = *(int*)arg;
    
    for (int i = 0; i < 3; i++) {
        counting_sem_wait(&sem);
        
        printf("Process %d acquired resource (count: %d)\n", process_id, atomic_load(&sem->count));
        shared_resource++;
        printf("Process %d: shared_resource = %d\n", process_id, shared_resource);
        sleep(1);
        
        counting_sem_signal(&sem);
        printf("Process %d released resource (count: %d)\n", process_id, atomic_load(&sem->count));
        sleep(1);
    }
    
    return NULL;
}

int main() {
    pthread_t threads[5];
    int ids[5];
    
    counting_sem_init(&sem, 2, 3);
    
    for (int i = 0; i < 5; i++) {
        ids[i] = i;
        pthread_create(&threads[i], NULL, process_function, &ids[i]);
    }
    
    for (int i = 0; i < 5; i++) {
        pthread_join(threads[i], NULL);
    }
    
    counting_sem_destroy(&sem);
    printf("Final shared_resource value: %d\n", shared_resource);
    return 0;
}
