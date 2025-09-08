#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define TOTAL_MEMORY_GB 16
#define TOTAL_PAGES 100
#define PAGE_SIZE_MB 160
#define PROCESS_UNIT_SIZE_MB 80
#define STARTING_ADDRESS 2000
#define MAX_PROCESS_UNITS 30

// Structure to hold process information
typedef struct {
    int processId;
    int startingAddress;
    int sizeInMB;
    int unusedSpaceMB;
    int pagesUsed;
} Process;

// Global variables
int memoryPages[TOTAL_PAGES];  // Array to track which process owns each page
Process processes[TOTAL_PAGES]; // Array to store process information
int processCount = 0;
int nextAvailablePage = 0;
int currentAddress = STARTING_ADDRESS;

// Function to initialize memory pages
void initializeMemory() {
    for (int i = 0; i < TOTAL_PAGES; i++) {
        memoryPages[i] = -1;  // -1 indicates free page
    }
}

// Function to allocate memory for a process
int allocateProcess(int processId, int processUnits) {
    // Calculate process size in MB
    int processSizeMB = processUnits * PROCESS_UNIT_SIZE_MB;

    // Calculate number of pages needed (round up)
    int pagesNeeded = (int)ceil((double)processSizeMB / PAGE_SIZE_MB);

    // Check if enough pages are available
    if (nextAvailablePage + pagesNeeded > TOTAL_PAGES) {
        return 0;  // Not enough memory
    }

    // Allocate pages to this process
    for (int i = nextAvailablePage; i < nextAvailablePage + pagesNeeded; i++) {
        memoryPages[i] = processId;
    }

    // Calculate unused space
    int totalAllocatedMB = pagesNeeded * PAGE_SIZE_MB;
    int unusedSpaceMB = totalAllocatedMB - processSizeMB;

    // Store process information
    processes[processCount].processId = processId;
    processes[processCount].startingAddress = currentAddress;
    processes[processCount].sizeInMB = processSizeMB;
    processes[processCount].unusedSpaceMB = unusedSpaceMB;
    processes[processCount].pagesUsed = pagesNeeded;

    // Update for next allocation
    currentAddress += totalAllocatedMB;
    nextAvailablePage += pagesNeeded;
    processCount++;

    return 1;  // Success
}

// Function to simulate user memory allocation
void userMemoryAllocation() {
    srand(time(NULL));  // Initialize random seed
    int processId = 1;

    printf("\n========== MEMORY ALLOCATION PROCESS ==========\n");
    printf("Starting memory allocation simulation...\n\n");

    while (nextAvailablePage < TOTAL_PAGES) {
        // Generate random number between 1 and 30 for process units
        int processUnits = (rand() % MAX_PROCESS_UNITS) + 1;

        // Calculate if this process can fit
        int processSizeMB = processUnits * PROCESS_UNIT_SIZE_MB;
        int pagesNeeded = (int)ceil((double)processSizeMB / PAGE_SIZE_MB);

        // Check if process can fit in remaining memory
        if (nextAvailablePage + pagesNeeded > TOTAL_PAGES) {
            printf("Process %d (Size: %d MB, Pages needed: %d) cannot fit in remaining memory.\n",
                   processId, processSizeMB, pagesNeeded);
            printf("Remaining pages: %d\n", TOTAL_PAGES - nextAvailablePage);
            break;
        }

        // Allocate the process
        if (allocateProcess(processId, processUnits)) {
            printf("Process %d allocated: Size = %d MB, Pages used = %d\n",
                   processId, processSizeMB, pagesNeeded);
        }

        processId++;
    }

    printf("\nMemory allocation completed. Total processes allocated: %d\n", processCount);
    printf("Pages used: %d out of %d\n", nextAvailablePage, TOTAL_PAGES);
}

// Function to print the summary report
void printSummaryReport() {
    printf("\n==================== MEMORY SUMMARY REPORT ====================\n");
    printf("Total Memory: %d GB (%d MB)\n", TOTAL_MEMORY_GB, TOTAL_MEMORY_GB * 1024);
    printf("Page Size: %d MB\n", PAGE_SIZE_MB);
    printf("Total Pages: %d\n", TOTAL_PAGES);
    printf("Pages Used: %d\n", nextAvailablePage);
    printf("Pages Free: %d\n\n", TOTAL_PAGES - nextAvailablePage);

    printf("%-12s %-25s %-25s %-15s\n",
           "Process Id", "Starting Memory Address", "Size of Process (MB)", "Unused Space (MB)");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < processCount; i++) {
        printf("%-12d %-25d %-25d %-15d\n",
               processes[i].processId,
               processes[i].startingAddress,
               processes[i].sizeInMB,
               processes[i].unusedSpaceMB);
    }

    printf("--------------------------------------------------------------------------------\n");

    // Calculate total memory statistics
    int totalAllocatedMB = 0;
    int totalUsedMB = 0;
    int totalUnusedMB = 0;

    for (int i = 0; i < processCount; i++) {
        totalUsedMB += processes[i].sizeInMB;
        totalUnusedMB += processes[i].unusedSpaceMB;
        totalAllocatedMB += (processes[i].pagesUsed * PAGE_SIZE_MB);
    }

    printf("\n========== MEMORY STATISTICS ==========\n");
    printf("Total Memory Allocated: %d MB (%.2f GB)\n",
           totalAllocatedMB, totalAllocatedMB / 1024.0);
    printf("Total Memory Used by Processes: %d MB (%.2f GB)\n",
           totalUsedMB, totalUsedMB / 1024.0);
    printf("Total Internal Fragmentation: %d MB (%.2f GB)\n",
           totalUnusedMB, totalUnusedMB / 1024.0);
    printf("Total Free Memory: %d MB (%.2f GB)\n",
           (TOTAL_PAGES - nextAvailablePage) * PAGE_SIZE_MB,
           ((TOTAL_PAGES - nextAvailablePage) * PAGE_SIZE_MB) / 1024.0);
    printf("Memory Utilization: %.2f%%\n",
           (totalUsedMB * 100.0) / (TOTAL_MEMORY_GB * 1024));
}

// Function to display memory page allocation map
void displayMemoryMap() {
    printf("\n========== MEMORY PAGE ALLOCATION MAP ==========\n");
    printf("Page allocation (P# = Process number, '.' = Free):\n\n");

    for (int i = 0; i < TOTAL_PAGES; i++) {
        if (memoryPages[i] == -1) {
            printf(" .  ");
        } else {
            printf("P%-3d", memoryPages[i]);
        }

        // New line every 10 pages for better readability
        if ((i + 1) % 10 == 0) {
            printf("  [Pages %d-%d]\n", i - 9, i);
        }
    }
    printf("\n");
}

int main() {
    printf("========================================\n");
    printf("    MEMORY MANAGEMENT SIMULATOR\n");
    printf("========================================\n");
    printf("System Configuration:\n");
    printf("- Total Memory: %d GB\n", TOTAL_MEMORY_GB);
    printf("- Total Pages: %d\n", TOTAL_PAGES);
    printf("- Page Size: %d MB\n", PAGE_SIZE_MB);
    printf("- Process Unit Size: %d MB\n", PROCESS_UNIT_SIZE_MB);
    printf("- Starting Address: %d\n", STARTING_ADDRESS);
    printf("========================================\n");

    // Initialize memory
    initializeMemory();

    // Run memory allocation simulation
    userMemoryAllocation();

    // Display memory map
    displayMemoryMap();

    // Print summary report
    printSummaryReport();

    return 0;
}
