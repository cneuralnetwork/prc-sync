# Process Synchronization Implementations

This repository contains C implementations of various process synchronization mechanisms.

## Files

1. **peterson.c** - Peterson's Solution for mutual exclusion between two processes
2. **test_and_set.c** - Mutual exclusion using test_and_set() atomic operation
3. **compare_and_swap.c** - Mutual exclusion using compare_and_swap() atomic operation
4. **bounded_waiting.c** - Bounded-waiting mutual exclusion with test_and_set()
5. **mutex_locks.c** - Mutex locks with acquire() and release() functions
6. **semaphore.c** - Basic semaphore implementation
7. **counting_semaphore.c** - Counting semaphore with maximum count limit
8. **binary_semaphore.c** - Binary semaphore (0 or 1 values only)
9. **no_busy_waiting.c** - Semaphore implementation with no busy waiting

## Compilation

```bash
make all
```

## Running

Each program can be run individually:

```bash
./peterson
./test_and_set
./compare_and_swap
./bounded_waiting
./mutex_locks
./semaphore
./counting_semaphore
./binary_semaphore
./no_busy_waiting
```

## Clean

```bash
make clean
```

All implementations use pthreads for demonstration and include proper synchronization mechanisms to prevent race conditions.
