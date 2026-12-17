// FCFS, SJF, Priority and Round Robin simulation with processes and signals.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>

// Constants for limits
#define MAX_PROCESSES 1000
#define MAX_NAME 51
#define MAX_DESC 101
#define MAX_LINE 256

// Structure to store process information
typedef struct {
    char name[MAX_NAME];
    char description[MAX_DESC];
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
    int waiting_time;
    pid_t pid;
    int executed;
    int index;
} Process;

// Global variable to track simulated system time
int current_time = 0;

// Signal handler for alarm signal (used in sleep_for)
void alarm_handler(int signum) { (void)signum; }

// Signal handler for SIGUSR1 (used in Round Robin)
void usr1_handler(int signum) { (void)signum; }

// Install a signal handler for a given signal number
void install_signal_handler(int signo, void (*handler)(int)) {
    struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(signo, &sa, NULL);
}

// Sleep function using alarm and pause for signal-safe delay
void sleep_for(int seconds) {
    install_signal_handler(SIGALRM, alarm_handler);
    alarm(seconds);
    pause();
}

// Create a child process to simulate CPU execution (with RR or non-RR mode)
void create_child(Process* p, int is_rr) {
    sigset_t block_mask, prev_mask;
    sigemptyset(&block_mask);
    sigaddset(&block_mask, SIGUSR1);
    sigprocmask(SIG_BLOCK, &block_mask, &prev_mask);

    pid_t pid = fork();
    if (pid == 0) {
        // Child process
        install_signal_handler(SIGUSR1, usr1_handler);
        sigprocmask(SIG_SETMASK, &prev_mask, NULL);

        if (is_rr) {
            while (1) {
                pause();  // Wait for signal
                exit(0);
            }
        } else {
            sleep_for(p->burst_time);
            _exit(0);
        }
    }
    // Parent assigns child pid
    p->pid = pid;
    sigprocmask(SIG_SETMASK, &prev_mask, NULL);
}

// Parse processes from CSV file into Process array
void parseCSV(const char* path, Process* processes, int* count) {
    FILE* file = fopen(path, "r");
    if (!file) {
        perror("Error opening CSV");
        exit(1);
    }

    char line[MAX_LINE];
    *count = 0;
    while (fgets(line, sizeof(line), file)) {
        sscanf(line, "%[^,],%[^,],%d,%d,%d",
               processes[*count].name,
               processes[*count].description,
               &processes[*count].arrival_time,
               &processes[*count].burst_time,
               &processes[*count].priority);
        processes[*count].index = *count;
        processes[*count].remaining_time = processes[*count].burst_time;
        processes[*count].executed = 0;
        (*count)++;
    }

    fclose(file);
}

// Comparator for arrival time (used in FCFS)
int compareArrival(const void* a, const void* b) {
    return ((Process*)a)->arrival_time - ((Process*)b)->arrival_time;
}

// Find the next arrival time of a process not yet executed
int findNextArrival(Process* processes, int n) {
    int min_time = -1;
    for (int i = 0; i < n; i++) {
        if (!processes[i].executed && processes[i].arrival_time > current_time) {
            if (min_time == -1 || processes[i].arrival_time < min_time) {
                min_time = processes[i].arrival_time;
            }
        }
    }
    return min_time;
}

// Tie-breaking for SJF: burst → arrival → index
int isBetterSJF(Process a, Process b) {
    if (a.burst_time != b.burst_time)
        return a.burst_time < b.burst_time;
    if (a.arrival_time != b.arrival_time)
        return a.arrival_time < b.arrival_time;
    return a.index < b.index;
}

// Tie-breaking for Priority: priority → arrival → index
int isBetterPriority(Process a, Process b) {
    if (a.priority != b.priority)
        return a.priority < b.priority;
    if (a.arrival_time != b.arrival_time)
        return a.arrival_time < b.arrival_time;
    return a.index < b.index;
}

// Run idle simulation until next process arrives
void runIdle(int end_time) {
    int temp = current_time;
    while (temp < end_time) {
        sleep_for(1);
        temp++;
    }
    printf("%d → %d: Idle.\n", current_time, end_time);
    current_time = temp;
}

// First Come First Served Scheduling
void scheduleFCFS(Process* processes, int n) {
    printf("══════════════════════════════════════════════\n");
    printf(">> Scheduler Mode : FCFS\n>> Engine Status  : Initialized\n");
    printf("──────────────────────────────────────────────\n\n");

    qsort(processes, n, sizeof(Process), compareArrival);
    int total_waiting = 0;

    for (int i = 0; i < n; i++) {
        if (processes[i].arrival_time > current_time) {
            runIdle(processes[i].arrival_time);
        }
        create_child(&processes[i], 0);
        waitpid(processes[i].pid, NULL, 0);
        printf("%d → %d: %s Running %s.\n",
               current_time, current_time + processes[i].burst_time,
               processes[i].name, processes[i].description);

        processes[i].waiting_time = current_time - processes[i].arrival_time;
        total_waiting += processes[i].waiting_time;

        current_time += processes[i].burst_time;
    }

    printf("\n──────────────────────────────────────────────\n");
    printf(">> Engine Status  : Completed\n>> Summary        :\n");
    printf("   └─ Average Waiting Time : %.2f time units\n", (float)total_waiting / n);
    printf(">> End of Report\n");
    printf("══════════════════════════════════════════════\n\n");
}

// Shortest Job First Scheduling
void scheduleSJF(Process* processes, int n) {
    printf("══════════════════════════════════════════════\n");
    printf(">> Scheduler Mode : SJF\n>> Engine Status  : Initialized\n");
    printf("──────────────────────────────────────────────\n\n");

    int total_waiting = 0, completed = 0;

    while (completed < n) {
        int index = -1;
        for (int i = 0; i < n; i++) {
            if (!processes[i].executed && processes[i].arrival_time <= current_time) {
                if (index == -1 || isBetterSJF(processes[i], processes[index]))
                    index = i;
            }
        }

        if (index == -1) {
            int next_arrival = findNextArrival(processes, n);
            if (next_arrival == -1) break;
            runIdle(next_arrival);
            continue;
        }

        create_child(&processes[index], 0);
        waitpid(processes[index].pid, NULL, 0);
        printf("%d → %d: %s Running %s.\n",
               current_time, current_time + processes[index].burst_time,
               processes[index].name, processes[index].description);

        processes[index].waiting_time = current_time - processes[index].arrival_time;
        total_waiting += processes[index].waiting_time;

        current_time += processes[index].burst_time;
        processes[index].executed = 1;
        completed++;
    }

    printf("\n──────────────────────────────────────────────\n");
    printf(">> Engine Status  : Completed\n>> Summary        :\n");
    printf("   └─ Average Waiting Time : %.2f time units\n", (float)total_waiting / n);
    printf(">> End of Report\n");
    printf("══════════════════════════════════════════════\n\n");
}

// Priority Scheduling
void schedulePriority(Process* processes, int n) {
    printf("══════════════════════════════════════════════\n");
    printf(">> Scheduler Mode : Priority\n>> Engine Status  : Initialized\n");
    printf("──────────────────────────────────────────────\n\n");

    int total_waiting = 0, completed = 0;

    while (completed < n) {
        int index = -1;
        for (int i = 0; i < n; i++) {
            if (!processes[i].executed && processes[i].arrival_time <= current_time) {
                if (index == -1 || isBetterPriority(processes[i], processes[index]))
                    index = i;
            }
        }

        if (index == -1) {
            int next_arrival = findNextArrival(processes, n);
            if (next_arrival == -1) break;
            runIdle(next_arrival);
            continue;
        }

        create_child(&processes[index], 0);
        waitpid(processes[index].pid, NULL, 0);
        printf("%d → %d: %s Running %s.\n",
               current_time, current_time + processes[index].burst_time,
               processes[index].name, processes[index].description);

        processes[index].waiting_time = current_time - processes[index].arrival_time;
        total_waiting += processes[index].waiting_time;

        current_time += processes[index].burst_time;
        processes[index].executed = 1;
        completed++;
    }

    printf("\n──────────────────────────────────────────────\n");
    printf(">> Engine Status  : Completed\n>> Summary        :\n");
    printf("   └─ Average Waiting Time : %.2f time units\n", (float)total_waiting / n);
    printf(">> End of Report\n");
    printf("══════════════════════════════════════════════\n\n");
}

// Round Robin Scheduling
void scheduleRR(Process* processes, int n, int timeQuantum) {
    printf("══════════════════════════════════════════════\n");
    printf(">> Scheduler Mode : Round Robin\n>> Engine Status  : Initialized\n");
    printf("──────────────────────────────────────────────\n\n");

    int completed = 0;

    // Initialize all processes
    for (int i = 0; i < n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].executed = 0;
        create_child(&processes[i], 1);
    }

    int index = 0;
    while (completed < n) {
        int found = 0;
        int checked = 0;

        while (checked < n) {
            int i = index % n;
            if (processes[i].remaining_time > 0 && processes[i].arrival_time <= current_time) {
                found = 1;
                int timeSlice = (processes[i].remaining_time > timeQuantum)
                                    ? timeQuantum
                                    : processes[i].remaining_time;

                kill(processes[i].pid, SIGUSR1); // Wake the child
                sleep_for(timeSlice);            // Simulate execution

                printf("%d → %d: %s Running %s.\n",
                       current_time, current_time + timeSlice,
                       processes[i].name, processes[i].description);
                current_time += timeSlice;
                processes[i].remaining_time -= timeSlice;

                if (processes[i].remaining_time == 0) {
                    waitpid(processes[i].pid, NULL, 0);
                    completed++;
                }

                index = (i + 1) % n;  // Move to next process
                break;  // Done for this tick
            }

            checked++;
            index = (index + 1) % n;
        }

        if (!found) {
            int next_arrival = findNextArrival(processes, n);
            if (next_arrival == -1) break;
            runIdle(next_arrival);
        }
    }

    printf("\n──────────────────────────────────────────────\n");
    printf(">> Engine Status  : Completed\n>> Summary        :\n");
    printf("   └─ Total Turnaround Time : %d time units\n\n", current_time);
    printf(">> End of Report\n");
    printf("══════════════════════════════════════════════\n");
}


// Entry point to run all scheduling simulations
void runCPUScheduler(char* processesCsvFilePath, int timeQuantum) {
    Process processes[MAX_PROCESSES];
    int count;
    parseCSV(processesCsvFilePath, processes, &count);

    current_time = 0;
    scheduleFCFS(processes, count);

    current_time = 0;
    for (int i = 0; i < count; i++) processes[i].executed = 0;
    scheduleSJF(processes, count);

    current_time = 0;
    for (int i = 0; i < count; i++) processes[i].executed = 0;
    schedulePriority(processes, count);

    current_time = 0;
    scheduleRR(processes, count, timeQuantum);
}
