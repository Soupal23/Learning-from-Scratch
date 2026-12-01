
/*
***********************************************************************
* Name       : Rajdeep Dhar
* Roll       : 002411001086
* Name       : Soupal Purkayastha
* Roll       : 002411001087
* Team No.   : 10
* Assignment : OS Assignment - 6
* Topic      : Multithreaded Programming
* Date       : 04/11/2026
*
* Assignment Details:
* 1. Initialize a global unsigned character array with 10^7 elements.
* 2. Divide the array into approximately equal segments among threads.
* 3. Find the local minimum in each segment and calculate the
*    global minimum using pthread_join().
* 4. Measure sequential and parallel execution times using gettimeofday().
* 5. Test 1, 2, 4, 8 and 16 threads.
* 6. Repeat each experiment five times and calculate average time.
* 7. Verify parallel results against sequential execution.
* 8. Calculate speedup and parallel efficiency.
* 9. Demonstrate thread lifecycle with and without pthread_join().
*
* Compilation:
* gcc -O2 -Wall -Wextra A3_10_ASN-6.c -o ass6 -lpthread
*
* Execution:
* ./ass6
* ./ass6 --join 4
* ./ass6 --no-join 4
***********************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/time.h>

#define SIZE 10000000
#define REPEATS 5

/* Global array */
unsigned char arr[SIZE];

typedef struct {
    size_t start, end;
    unsigned char min;
    int id, show;
} Data;

/* Calculate time in milliseconds */
double get_time(struct timeval start, struct timeval end) {
    return (end.tv_sec - start.tv_sec) * 1000.0 +
           (end.tv_usec - start.tv_usec) / 1000.0;
}

/* Worker thread function */
void *find_min(void *arg) {
    Data *d = (Data *)arg;
    struct timeval start, end;

    if (d->show) {
        printf("[Worker %d | TID %lu] STARTED | Segment [%zu, %zu)\n",
               d->id, (unsigned long)pthread_self(),
               d->start, d->end);
        gettimeofday(&start, NULL);
    }

    d->min = 255;

    for (size_t i = d->start; i < d->end; i++) {
        if (arr[i] < d->min)
            d->min = arr[i];
    }

    if (d->show) {
        gettimeofday(&end, NULL);

        printf("[Worker %d | TID %lu] COMPLETED | Minimum: %u | Time: %.3f ms\n",
               d->id, (unsigned long)pthread_self(),
               d->min, get_time(start, end));
    }

    return &d->min;
}

/* Sequential minimum */
unsigned char sequential_min(void) {
    unsigned char min = 255;

    for (size_t i = 0; i < SIZE; i++) {
        if (arr[i] < min)
            min = arr[i];
    }

    return min;
}

/* Parallel minimum using Pthreads */
unsigned char parallel_min(int n, int show, double *time_taken) {
    pthread_t threads[n];
    Data data[n];
    unsigned char local_min[n];

    unsigned char global_min = 255;

    struct timeval start, end;
    gettimeofday(&start, NULL);

    /* Divide array and create threads */
    for (int i = 0; i < n; i++) {
        data[i].start = (size_t)i * SIZE / n;
        data[i].end = (size_t)(i + 1) * SIZE / n;
        data[i].id = i + 1;
        data[i].show = show;

        if (pthread_create(&threads[i], NULL,
                           find_min, &data[i]) != 0) {
            printf("Thread creation failed\n");

            for (int j = 0; j < i; j++)
                pthread_join(threads[j], NULL);

            exit(1);
        }
    }

    /* Join threads and collect results */
    for (int i = 0; i < n; i++) {
        void *result = NULL;

        if (pthread_join(threads[i], &result) != 0 ||
            result == NULL) {
            printf("Thread joining failed\n");
            exit(1);
        }

        local_min[i] = *(unsigned char *)result;

        if (local_min[i] < global_min)
            global_min = local_min[i];
    }

    gettimeofday(&end, NULL);
    *time_taken = get_time(start, end);

    if (show) {
        printf("\nCollected Results:\n");

        for (int i = 0; i < n; i++)
            printf("Worker %-2d | Local Minimum: %u\n",
                   i + 1, local_min[i]);

        printf("Global Minimum: %u\n", global_min);
    }

    return global_min;
}

/* Demonstrate execution without pthread_join */
void no_join_demo(int n) {
    pthread_t threads[n];
    Data *data = calloc(n, sizeof(Data));

    if (data == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    printf("\n========== NO-JOIN DEMONSTRATION ==========\n");

    for (int i = 0; i < n; i++) {
        data[i].start = (size_t)i * SIZE / n;
        data[i].end = (size_t)(i + 1) * SIZE / n;
        data[i].id = i + 1;
        data[i].show = 1;

        if (pthread_create(&threads[i], NULL,
                           find_min, &data[i]) != 0) {
            printf("Thread creation failed\n");
            pthread_exit(NULL);
        }
    }

    printf("\nMain thread exits without joining workers.\n");
    fflush(stdout);

    /* Keep data alive while workers execute */
    pthread_exit(NULL);
}

/* Sequential and parallel benchmark */
void benchmark(void) {
    struct timeval start, end;
    double total = 0;
    unsigned char seq_min;

    /* Sequential execution */
    for (int i = 0; i < REPEATS; i++) {
        gettimeofday(&start, NULL);
        seq_min = sequential_min();
        gettimeofday(&end, NULL);

        total += get_time(start, end);
    }

    double seq_avg = total / REPEATS;

    printf("\n========== SEQUENTIAL BASELINE ==========\n");
    printf("Minimum Value  : %u\n", seq_min);
    printf("Average Time   : %.3f ms\n", seq_avg);

    /* Parallel benchmark */
    int counts[] = {1, 2, 4, 8, 16};

    printf("\n========== PARALLEL BENCHMARK ==========\n");
    printf("Array Size : %d elements\n", SIZE);
    printf("Repetitions: %d\n\n", REPEATS);

    printf("%-10s %-20s %-12s %-12s\n",
           "Threads", "Avg. Time (ms)", "Speedup", "Efficiency");

    printf("------------------------------------------------------\n");

    for (int i = 0; i < 5; i++) {
        int n = counts[i];
        total = 0;

        for (int j = 0; j < REPEATS; j++) {
            double parallel_time;

            unsigned char result =
                parallel_min(n, 0, &parallel_time);

            if (result != seq_min) {
                printf("Error: Result mismatch for %d threads.\n", n);
                return;
            }

            total += parallel_time;
        }

        double avg = total / REPEATS;
        double speedup = seq_avg / avg;
        double efficiency = (speedup / n) * 100.0;

        printf("%-10d %-20.3f %-12.2f %.2f%%\n",
               n, avg, speedup, efficiency);
    }

    printf("------------------------------------------------------\n");
}

int main(int argc, char *argv[]) {
    int mode = 0;
    int n = 4;

    /*
       Default: benchmark with joining.
       --join N: lifecycle demonstration with joining.
       --no-join N: lifecycle demonstration without joining.
    */

    if (argc == 1) {
        mode = 0;
    }
    else if (argc == 3 &&
             (strcmp(argv[1], "--join") == 0 ||
              strcmp(argv[1], "--no-join") == 0)) {

        char *end;
        long value = strtol(argv[2], &end, 10);

        if (*argv[2] == '\0' || *end != '\0' ||
            (value != 1 && value != 2 && value != 4 &&
             value != 8 && value != 16)) {
            printf("Thread count must be 1, 2, 4, 8 or 16.\n");
            return 1;
        }

        n = (int)value;
        mode = strcmp(argv[1], "--no-join") == 0 ? 2 : 1;
    }
    else {
        printf("Usage:\n");
        printf("  %s\n", argv[0]);
        printf("  %s --join N\n", argv[0]);
        printf("  %s --no-join N\n", argv[0]);
        return 1;
    }

    /* Initialize global array: 1, 2, ..., 255, repeating */
    for (size_t i = 0; i < SIZE; i++)
        arr[i] = (unsigned char)(i % 255 + 1);

    if (mode == 0) {
        printf("Array Size: %d elements\n", SIZE);
        benchmark();
    }
    else if (mode == 1) {
        printf("\n========== JOIN DEMONSTRATION ==========\n");
        double time_taken;

        unsigned char result = parallel_min(n, 1, &time_taken);

        printf("\nAll %d workers joined.\n", n);
        printf("Global Minimum: %u\n", result);
        printf("Total Parallel Time: %.3f ms\n", time_taken);
    }
    else {
        no_join_demo(n);
    }

    return 0;
}

