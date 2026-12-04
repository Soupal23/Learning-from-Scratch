/*
***********************************************************************
- Name       : Rajdeep Dhar
- Roll       : 002411001086
- Name       : Soupal Purkayastha
- Roll       : 002411001087
- Team No.   : 10
- Assignment : OS Assignment - V
- Date       : 16/10/2026
*
- Assignment Details:
- 1. Investigate memory usage and possible causes of Linux slowdown.
- 2. Measure user time, system time, elapsed time, and maximum RSS.
- 3. Allocate and touch memory using malloc() and inspect the process.
- 4. Examine dynamic memory usage and process memory statistics.
- 5. Inspect a process memory map and identify its memory regions.
- 6. Examine current memory status.
- 7. Determine the system page size.
*
- Input Description:
- No command-line input is required. The program allocates 256 MiB,
- touches one byte per system page, and waits for 30 seconds.
*
- Output Description:
- Prints the process ID and allocation status for inspection using
- Linux memory commands.
*
- Compilation Command:
- gcc -Wall -Wextra -O2 A3_10_ASN-5.c -o A3_10_ASN-5
*
- Execution Sequence:
- ./A3_10_ASN-5
- /usr/bin/time -v ./A3_10_ASN-5
- ./A3_10_ASN-5 &
***********************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    size_t size = 256UL * 1024 * 1024;
    char *memory = malloc(size);
    long page_size = sysconf(_SC_PAGESIZE);

    if (memory == NULL || page_size <= 0) {
        printf("Memory allocation failed\n");
        free(memory);
        return 1;
    }

    volatile char *p = memory;
    for (size_t i = 0; i < size; i += (size_t)page_size)
        p[i] = 1;

    printf("PID: %d\n", (int)getpid());
    printf("Allocated and touched 256 MiB. Running for 30 seconds.\n");
    fflush(stdout);

    sleep(30);
    free(memory);
    return 0;
}