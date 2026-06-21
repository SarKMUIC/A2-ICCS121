#include <stdio.h>
#include <string.h>
#include "transaction.h"

int main(void) {
    printf("Welcome to your Personal Finance Tracker!\n\n");

    char choice;
    printf("Would you like to resume your previous session? (y/n): ");
    scanf(" %c", &choice);

    TransactionNode* head = NULL;

    if (choice == 'y' || choice == 'Y') {
        printf("\nResuming from last session...\n");
        head = load_transactions("logs/transaction_log.txt");
        printf("Previous transactions loaded.\n");
    } else {
        printf("\nStarting a fresh session.\n");
    }

    // Print the initial balance upon startup
    double initial_balance = calculate_balance(head);
    printf("\nCurrent Balance: $%.2f\n", initial_balance);
    if (initial_balance >= 0) {
        printf("Budget Status: Within Budget\n\n");
    } else {
        printf("Budget Status: Over Budget!\n\n");
    }

    // The main command loop
    char command[50];
    while (1) {
        printf("Enter command: ");
        scanf(" %[^\n]", command); // Reads an entire line including spaces

        if (strcmp(command, "quit") == 0) {
            printf("Saving transactions to file...\n");
            save_and_cleanup(head, "logs/transaction_log.txt");
            printf("Done. Exiting program.\n");
            break;
        }
        else if (strcmp(command, "print") == 0) {
            print_transactions(head);
        } 
        else if (strcmp(command, "add income") == 0) {
            head = add_transaction(head, INC);
        }
        else if (strcmp(command, "add expense") == 0) {
            head = add_transaction(head, EXP);
        }
        else if (strncmp(command, "delete ", 7) == 0) {
            // Extract the number typed after "delete"
            int pos;
            if (sscanf(command, "delete %d", &pos) == 1) {
                head = delete_transaction(head, pos);
            } else {
                printf("Error: Please provide a valid position (e.g., 'delete 3').\n\n");
            }
        }
        else {
            printf("Unknown command. Try 'print', 'add income', 'add expense', 'delete <pos>', or 'quit'.\n\n");
        }
    }
    return 0;
}