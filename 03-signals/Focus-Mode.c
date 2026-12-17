// Blocks signals during a round and handles the pending ones afterwards.

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

// Define 3 signal types to simulate distractions
#define SIG_EMAIL SIGUSR1        // Email notification
#define SIG_REMINDER SIGUSR2     // Reminder to pick up delivery
#define SIG_DOORBELL SIGINT      // Doorbell (food delivery)

// Empty handlers: the signals only need a disposition; sigpending reports them
void handle_email(int signum) { (void)signum; }

void handle_reminder(int signum) { (void)signum; }

void handle_doorbell(int signum) { (void)signum; }

// Print the input prompt/menu
void print_menu() {
    printf("\nSimulate a distraction:\n");
    printf("  1 = Email notification\n");
    printf("  2 = Reminder to pick up delivery\n");
    printf("  3 = Doorbell Ringing\n");
    printf("  q = Quit\n");
    printf(">> ");
}

// Main function that implements Focus Mode
void runFocusMode(int numOfRounds, int duration) {
    struct sigaction sa;
    sigset_t blocked_signals;

    // Initialize signal handler settings
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);  // No signals blocked inside handlers

    // Register signal handlers
    sa.sa_handler = handle_email;
    sigaction(SIG_EMAIL, &sa, NULL);

    sa.sa_handler = handle_reminder;
    sigaction(SIG_REMINDER, &sa, NULL);

    sa.sa_handler = handle_doorbell;
    sigaction(SIG_DOORBELL, &sa, NULL);

    // Prepare the set of signals to block during focus rounds
    sigemptyset(&blocked_signals);
    sigaddset(&blocked_signals, SIG_EMAIL);
    sigaddset(&blocked_signals, SIG_REMINDER);
    sigaddset(&blocked_signals, SIG_DOORBELL);

    printf("Entering Focus Mode. All distractions are blocked.\n");

    for (int round = 1; round <= numOfRounds; round++) {
        // Round header
        printf("══════════════════════════════════════════════\n");
        printf("                Focus Round %d                \n", round);
        printf("──────────────────────────────────────────────\n");

        // Block all distractions (signals)
        sigprocmask(SIG_BLOCK, &blocked_signals, NULL);
        int quit = 0;
        // Prompt user for input N times or until 'q' is entered
        for (int i = 0; i < duration && !quit; i++) {
            print_menu();
            char input[3];
            if (fgets(input, sizeof(input), stdin) == NULL) {
                quit = 1;  // End of input
                break;
            }
            switch (input[0])
            {
            case 'q':
                quit = 1;
                break;
            case '1':
                raise(SIG_EMAIL);  // Simulate email signal
                break;
            case '2':
                raise(SIG_REMINDER);  // Simulate reminder
                break;
            case '3':
                raise(SIG_DOORBELL);  // Simulate doorbell
                break;

            default:
                break;
            }
        }

        // End of round — check and handle pending distractions
        printf("──────────────────────────────────────────────\n");
        printf("        Checking pending distractions...      \n");
        printf("──────────────────────────────────────────────\n");

        sigset_t pending;
        sigpending(&pending);  // Get list of pending signals
        // Unblock all at once BEFORE checking outcomes
        sigprocmask(SIG_UNBLOCK, &blocked_signals, NULL);
        int any_pending = 0;  // Track if any distractions were pending
        // Handle email if it was pending
        if (sigismember(&pending, SIG_EMAIL)) {
            any_pending = 1;
            printf(" - Email notification is waiting.\n");
            printf("[Outcome:] The TA announced: Everyone get 100 on the exercise!\n");
        }

        // Handle reminder if it was pending
        if (sigismember(&pending, SIG_REMINDER)) {
            any_pending = 1;
            printf(" - You have a reminder to pick up your delivery.\n");
            printf("[Outcome:] You picked it up just in time.\n");
        }

        // Handle doorbell if it was pending
        if (sigismember(&pending, SIG_DOORBELL)) {
            any_pending = 1;
            printf(" - The doorbell is ringing.\n");
            printf("[Outcome:] Food delivery is here.\n");
        }

        if (!any_pending) {
            // No distractions this round
            printf("No distractions reached you this round.\n");
        }

        // End of round
        printf("──────────────────────────────────────────────\n");
        printf("             Back to Focus Mode.              \n");
        printf("══════════════════════════════════════════════\n");
    }

    // End of simulation
    printf("\nFocus Mode complete. All distractions are now unblocked.\n");
}
