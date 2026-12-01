/*
***********************************************************************
- Name       : Rajdeep Dhar
- Roll       : 002411001086
- Name       : Soupal Purkayastha
- Roll       : 002411001087
- Team No.   : 10
- Assignment : OS Assignment - IV
- Date       : 08/10/2026
*
- Assignment Details:
- Simulate a Memory Management module to perform:
- 1. Virtual address (6-bit) to physical page address translation.
- 2. Generation of the page reference string.
- 3. Page fault calculation using FIFO page replacement.
- 4. Page fault calculation using LRU page replacement.
- 5. Page fault calculation using Optimal (OPT) page replacement.
*
- Input Description:
- The choice of algorithm (FIFO, LRU, OPT) is passed as a command 
- line argument. The virtual addresses are kept in the program.
*
- Output Description:
- Displays the address translation process, the reference string, 
- the sequence of page faults mapping to virtual addresses, and the 
- total page fault count for the selected replacement algorithm.
*
- Compilation Command:
- gcc A3_10_ASN-4.c
*
- Execution Sequence:
- ./a.out FIFO
- ./a.out LRU
- ./a.out OPT
*
***********************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helper to print the frames array with '-' for empty slots
void print_row(int step, int page, int is_fault, int frames[], int f) {
    printf("%-5d %-5d %-11s [ ", step, page, is_fault ? "PAGE FAULT" : "HIT");
    for (int i = 0; i < f; i++) {
        if (frames[i] == -1) printf("- ");
        else printf("%d ", frames[i]);
    }
    printf("]\n");
}

// Print address translation & reference string
void print_translation(int va[], int ref[], int n) {
    printf("PART (a): Address Translation Process\n\n");
    for (int i = 0; i < n; i++) {
        ref[i] = va[i] / 16;
        printf("VA %-2d \t->\t Page: %d \t Offset: %-2d\n", va[i], ref[i], va[i] % 16);
    }

    printf("\nReference String (Page Numbers):\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", ref[i]);
    }
    printf("\n\n");
}

// FIFO Page Replacement
void fifo(int ref[], int n, int f) {
    int frames[3] = {-1, -1, -1};
    int faults = 0, hits = 0, ptr = 0;
    
    printf("PART (b): FIFO PAGE REPLACEMENT\n\n");
    printf("%-5s %-5s %-11s %s\n", "Step", "Page", "Result", "Frames");
    
    for (int i = 0; i < n; i++) {
        int found = 0;
        
        for (int j = 0; j < f; j++) {
            if (frames[j] == ref[i]) found = 1;
        }
        
        if (!found) {
            frames[ptr] = ref[i];
            ptr = (ptr + 1) % f;
            faults++;
            print_row(i + 1, ref[i], 1, frames, f);
        } else {
            hits++;
            print_row(i + 1, ref[i], 0, frames, f);
        }
    }
    printf("\nTotal FIFO Page Faults = %d\n", faults);
    printf("Total FIFO Page Hits   = %d\n", hits);
}

// LRU Page Replacement
void lru(int ref[], int n, int f) {
    int frames[3] = {-1, -1, -1}, time[3] = {-1,-1,-1};
    int faults = 0, hits = 0;
    
    printf("PART (c): LRU PAGE REPLACEMENT\n\n");
    printf("%-5s %-5s %-11s %s\n", "Step", "Page", "Result", "Frames");

    for (int i = 0; i < n; i++) {
        int found = 0, min_time = i, lru_idx = 0;
        
        for (int j = 0; j < f; j++) {
            if (frames[j] == ref[i]) {
                found = 1;
                time[j] = i; 
                break;
            }
            if (time[j] < min_time) {
                min_time = time[j];
                lru_idx = j;
            }
        }
        
        if (!found) {
            frames[lru_idx] = ref[i];
            time[lru_idx] = i;
            faults++;
            print_row(i + 1, ref[i], 1, frames, f);
        } else {
            hits++;
            print_row(i + 1, ref[i], 0, frames, f);
        }
    }
    printf("\nTotal LRU Page Faults = %d\n", faults);
    printf("Total LRU Page Hits   = %d\n", hits);
}

// Helper for OPT
int get_opt_idx(int frames[], int ref[], int n, int current, int f) {
    int res = -1, farthest = current - 1;
    for (int i = 0; i < f; i++) {
        int j;
        for (j = current; j < n; j++) {
            if (frames[i] == ref[j]) {
                if (j > farthest) {
                    farthest = j;
                    res = i;
                }
                break;
            }
        }
        if (j == n) return i; 
    }
    return (res == -1) ? 0 : res;
}

// Optimal Page Replacement
void optimal(int ref[], int n, int f) {
    int frames[3] = {-1, -1, -1};
    int faults = 0, hits = 0;
    
    printf("PART (d): OPTIMAL PAGE REPLACEMENT\n\n");
    printf("%-5s %-5s %-11s %s\n", "Step", "Page", "Result", "Frames");

    for (int i = 0; i < n; i++) {
        int found = 0, empty_idx = -1;
        
        for (int j = 0; j < f; j++) {
            if (frames[j] == ref[i]) {
                found = 1;
                break;
            }
            if (frames[j] == -1 && empty_idx == -1) empty_idx = j;
        }
        
        if (!found) {
            if (empty_idx != -1) {
                frames[empty_idx] = ref[i]; 
            } else {
                int replace_idx = get_opt_idx(frames, ref, n, i + 1, f);
                frames[replace_idx] = ref[i];
            }
            faults++;
            print_row(i + 1, ref[i], 1, frames, f);
        } else {
            hits++;
            print_row(i + 1, ref[i], 0, frames, f);
        }
    }
    printf("\nTotal Optimal Page Faults = %d\n", faults);
    printf("Total Optimal Page Hits   = %d\n", hits);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: ./a.out <FIFO|LRU|OPT>\n");
        return 1;
    }
    int n = 6; 
    int va[6]={0,16,32,0,16,32};
    
    int f = 3; 
    int ref[6];
    
    print_translation(va, ref, n);

    if (strcmp(argv[1], "FIFO") == 0) {
        fifo(ref, n, f);
    } 
    else if (strcmp(argv[1], "LRU") == 0) {
        lru(ref, n, f);
    } 
    else if (strcmp(argv[1], "OPT") == 0) {
        optimal(ref, n, f);
    } 
    else {
        printf("Invalid algorithm. Please pass FIFO, LRU, or OPT.\n");
    }

    return 0;
}
