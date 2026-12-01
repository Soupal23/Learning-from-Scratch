/*
***********************************************************************
- Name       : Rajdeep Dhar
- Roll       : 002411001086
- Name       : Soupal Purkayastha
- Roll       : 002411001087
- Team No.   : 10
- Assignment : OS Assignment - 7
- Topic      : Producer-Consumer Problem (Shared Memory & Semaphores)
- Date       : 23/11/2026
*
- Assignment Details:
- 1. Create a fixed-size circular buffer (capacity 8) in shared memory.
- 2. Initialize process-shared POSIX semaphores (mutex = 1,
-    empty_slots = 8, full_slots = 0) for synchronization.
- 3. Fork a child process (Producer) to generate characters A to Z,
-    write them to the shared buffer, and signal data availability.
- 4. Use the parent process (Consumer) to wait for data, read and
-    remove characters from the buffer, and signal free space.
- 5. Display PIDs, buffer capacity, initial semaphore values, and
-    every production/consumption event with its buffer position.
- 6. Print total produced and consumed counts and verify that the
-    consumed sequence is exactly A through Z.
- 7. Wait for child termination and release all IPC resources
-    (semaphores and shared memory).
*
- Compilation:
- gcc -Wall -Wextra A3_10_ASN-7.c -o ass7 -pthread
*
- Execution:
- ./ass7
***********************************************************************
*/

#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#define SHM_NAME    "/prod_cons_shm"
#define BUFFER_SIZE 8
#define TOTAL_ITEMS 26

typedef struct {
    char buffer[BUFFER_SIZE];
    int in;
    int out;
    int produced_count;
    int consumed_count;

    sem_t mutex;        /* 1: locks buffer access */
    sem_t empty_slots;  /* BUFFER_SIZE: tracks free space */
    sem_t full_slots;   /* 0: tracks available items */
} SharedData;

static void exit_with_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

static SharedData *init_shared_memory(void) {
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        exit_with_error("shm_open failed");
    }

    if (ftruncate(shm_fd, sizeof(SharedData)) == -1) {
        exit_with_error("ftruncate failed");
    }

    SharedData *shm = mmap(NULL, sizeof(SharedData), PROT_READ | PROT_WRITE,
                           MAP_SHARED, shm_fd, 0);
    close(shm_fd); /* fd is no longer needed once mapped */

    if (shm == MAP_FAILED) {
        exit_with_error("mmap failed");
    }

    memset(shm->buffer, '\0', sizeof(shm->buffer));
    shm->in = 0;
    shm->out = 0;
    shm->produced_count = 0;
    shm->consumed_count = 0;

    /* pshared = 1 shares the semaphores between parent and child processes */
    if (sem_init(&shm->mutex, 1, 1) == -1 ||
        sem_init(&shm->empty_slots, 1, BUFFER_SIZE) == -1 ||
        sem_init(&shm->full_slots, 1, 0) == -1) {
        exit_with_error("sem_init failed");
    }

    return shm;
}

static void run_producer(SharedData *shm) {
    sem_wait(&shm->mutex);
    printf("Child (Producer)  PID: %d | Parent PID: %d\n", getpid(), getppid());
    fflush(stdout);
    sem_post(&shm->mutex);

    for (int i = 0; i < TOTAL_ITEMS; i++) {
        char item = 'A' + i;

        sem_wait(&shm->empty_slots); /* Wait for free buffer space */
        sem_wait(&shm->mutex);       /* Enter critical section */

        int pos = shm->in;
        shm->buffer[pos] = item;
        shm->in = (shm->in + 1) % BUFFER_SIZE;
        shm->produced_count++;
        int val;
        sem_getvalue(&shm->empty_slots,&val);
        
        printf("Producer: Produced %c at buffer position %d\n", item, pos);
        if(val==0) printf("Buffer is FULL \n");
        fflush(stdout);

        sem_post(&shm->mutex);       /* Leave critical section */
        sem_post(&shm->full_slots);  /* Signal consumer that data is ready */
    }
}

static void run_consumer(SharedData *shm, char consumed_seq[]) {
    sleep(2);
    for (int i = 0; i < TOTAL_ITEMS; i++) {
        sem_wait(&shm->full_slots);  /* Wait until data is available */
        sem_wait(&shm->mutex);       /* Enter critical section */

        int pos = shm->out;
        char item = shm->buffer[pos];
        shm->buffer[pos] = '\0';     /* Remove item from buffer */
        shm->out = (shm->out + 1) % BUFFER_SIZE;
        shm->consumed_count++;

        printf("Consumer: Consumed %c from buffer position %d\n", item, pos);
        fflush(stdout);

        sem_post(&shm->mutex);       /* Leave critical section */
        sem_post(&shm->empty_slots); /* Signal producer that space is free */

        consumed_seq[i] = item;
    }
    consumed_seq[TOTAL_ITEMS] = '\0';
}

static void verify_sequence(const char consumed_seq[]) {
    const char *expected = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    printf("\nConsumed Sequence: %s\n", consumed_seq);
    if (strcmp(consumed_seq, expected) == 0) {
        printf("Verification: PASSED (Consumed sequence is exactly A through Z)\n");
    } else {
        printf("Verification: FAILED (Expected %s)\n", expected);
    }
}

static void cleanup_shared_memory(SharedData *shm) {
    sem_destroy(&shm->mutex);
    sem_destroy(&shm->empty_slots);
    sem_destroy(&shm->full_slots);

    munmap(shm, sizeof(SharedData));
    shm_unlink(SHM_NAME);
}

int main(void) {
    SharedData *shm = init_shared_memory();

    printf("Buffer Capacity    : %d\n", BUFFER_SIZE);
    printf("Initial Semaphores : mutex = 1, empty_slots = %d, full_slots = 0\n\n",
           BUFFER_SIZE);
    fflush(stdout); /* Flush before fork so output is not duplicated */

    pid_t pid = fork();
    if (pid < 0) {
        cleanup_shared_memory(shm);
        exit_with_error("fork failed");
    }

    if (pid == 0) {
        /* Child process: Producer */
        run_producer(shm);
        munmap(shm, sizeof(SharedData));
        exit(EXIT_SUCCESS);
    }

    /* Parent process: Consumer */
    sem_wait(&shm->mutex);
    printf("Parent (Consumer) PID: %d | Child PID:  %d\n\n", getpid(), pid);
    fflush(stdout);
    sem_post(&shm->mutex);

    char consumed_seq[TOTAL_ITEMS + 1];
    run_consumer(shm, consumed_seq);

    /* Wait for child to finish before reading final counts and releasing IPC */
    int status = 0;
    waitpid(pid, &status, 0);

    printf("\n=== Summary ===\n");
    printf("Total Produced: %d\n", shm->produced_count);
    printf("Total Consumed: %d\n", shm->consumed_count);
    verify_sequence(consumed_seq);

    cleanup_shared_memory(shm);

    if (WIFEXITED(status)) {
        printf("Cleanup: Child process (PID %d) terminated with status %d.\n",
               pid, WEXITSTATUS(status));
    }
    printf("Cleanup: Semaphores destroyed and shared memory released.\n");

    return EXIT_SUCCESS;
}
