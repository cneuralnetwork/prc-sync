CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pthread
TARGETS = peterson test_and_set compare_and_swap bounded_waiting mutex_locks semaphore counting_semaphore binary_semaphore no_busy_waiting

all: $(TARGETS)

peterson: peterson.c
	$(CC) $(CFLAGS) -o peterson peterson.c

test_and_set: test_and_set.c
	$(CC) $(CFLAGS) -o test_and_set test_and_set.c

compare_and_swap: compare_and_swap.c
	$(CC) $(CFLAGS) -o compare_and_swap compare_and_swap.c

bounded_waiting: bounded_waiting.c
	$(CC) $(CFLAGS) -o bounded_waiting bounded_waiting.c

mutex_locks: mutex_locks.c
	$(CC) $(CFLAGS) -o mutex_locks mutex_locks.c

semaphore: semaphore.c
	$(CC) $(CFLAGS) -o semaphore semaphore.c

counting_semaphore: counting_semaphore.c
	$(CC) $(CFLAGS) -o counting_semaphore counting_semaphore.c

binary_semaphore: binary_semaphore.c
	$(CC) $(CFLAGS) -o binary_semaphore binary_semaphore.c

no_busy_waiting: no_busy_waiting.c
	$(CC) $(CFLAGS) -o no_busy_waiting no_busy_waiting.c

clean:
	rm -f $(TARGETS)

.PHONY: all clean
