#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "transaction.h"

TransactionNode* load_transactions(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("No previous log found. Starting fresh.\n");
        return NULL;
    }

    TransactionNode* head = NULL;
    TransactionNode* tail = NULL;
    char line[256];

    while (fgets(line, sizeof(line), file)) {
        // Skip comments or empty lines
        if (line[0] == '#' || line[0] == '\n') continue;

        // Allocate memory
        TransactionNode* new_node = (TransactionNode*)malloc(sizeof(TransactionNode));
        new_node->state = STATE_SAVED; // Coming from file, so it's already saved
        new_node->next = NULL;

        // Doccument the format of TYPE|DESCRIPTION|AMOUNT
        char type_str[10];
        sscanf(line, "%[^|]|%[^|]|%lf", type_str, new_node->description, &new_node->amount);

        if (strcmp(type_str, "INC") == 0) {
            new_node->type = INC;
        } else {
            new_node->type = EXP;
        }

        // Link the node to the end of our lust
        if (head == NULL) {
            head = new_node;
            tail = new_node;
        } else {
            tail->next = new_node;
            tail = new_node;
        }
    }

    fclose(file);
    return head;
}

double calculate_balance(TransactionNode* head) {
    double balance = 0.0;
    TransactionNode* current = head;
    
    while (current != NULL) {
        // Add non marked stuff
        if (current->state != STATE_DELETED) {
            balance += current->amount; // Expenses are already negative numbers
        }
        current = current->next;
    }
    return balance;
}

void print_transactions(TransactionNode* head) {
    printf("\n[ Transactions ]\n");
    TransactionNode* current = head;
    int count = 1;

    while (current != NULL) {
        // Figure out which label to print based on the node state
        char state_label[20];
        if (current->state == STATE_SAVED) strcpy(state_label, "(saved)");
        else if (current->state == STATE_NEW) strcpy(state_label, "(new)");
        else if (current->state == STATE_INSERTED) strcpy(state_label, "+++ i");
        else if (current->state == STATE_DELETED) strcpy(state_label, "--- d");

        // Print the row. %+.2f forces a + or - sign in front of the amount
        printf("%d. %-18s %+.2f \t%s\n", count, current->description, current->amount, state_label);
        
        count++;
        current = current->next;
    }

    double balance = calculate_balance(head);
    printf("\nCurrent Balance: $%.2f\n", balance);
    
    if (balance >= 0) {
        printf("Budget Status: Within Budget\n\n");
    } else {
        printf("Budget Status: Over Budget!\n\n");
    }
}

TransactionNode* add_transaction(TransactionNode* head, TransactionType type) {
    // 1. Allocate memory 
    TransactionNode* new_node = (TransactionNode*)malloc(sizeof(TransactionNode));
    new_node->type = type;
    new_node->next = NULL;

    // 2. Input
    printf("Enter %s description: ", type == INC ? "income" : "expense");
    scanf(" %[^\n]", new_node->description);
    
    printf("Enter amount: ");
    double amount;
    scanf("%lf", &amount);
    
    // Validate amount is positive
    if (amount < 0) {
        printf("Error: Amount must be a positive number. Transaction cancelled.\n\n");
        free(new_node);
        return head;
    }

    // Expenses are stored as negative values
    if (type == EXP) {
        new_node->amount = -amount;
    } else {
        new_node->amount = amount;
    }

    // 3. Ask for position
    int position;
    printf("Insert at position (Enter 0 for end of list): ");
    scanf("%d", &position);

    // 4. List Insertion Logic
    if (position == 0) {
        new_node->state = STATE_NEW;
        printf("%s added.\n", type == INC ? "Income" : "Expense");
        
        // Append to the end
        if (head == NULL) {
            return new_node;
        }
        TransactionNode* current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    } else {
        new_node->state = STATE_INSERTED;
        
        // Insert at beginning
        if (position == 1) {
            new_node->next = head;
            head = new_node;
        } else {
            // Insert in the middle
            TransactionNode* current = head;
            for (int i = 1; i < position - 1 && current != NULL; i++) {
                current = current->next;
            }
            
            if (current == NULL) {
                printf("Error: Position out of bounds. Appending to end instead.\n");
                // Lazy beginner fallback: just append it if they give a bad position
                TransactionNode* temp = head;
                while (temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = new_node;
            } else {
                new_node->next = current->next;
                current->next = new_node;
            }
        }
        printf("%s added at position %d.\n", type == INC ? "Income" : "Expense", position);
    }

    // Print the updated balance
    double balance = calculate_balance(head);
    printf("\nCurrent Balance: $%.2f\n", balance);
    if (balance >= 0) {
        printf("Budget Status: Within Budget\n\n");
    } else {
        printf("Budget Status: Over Budget!\n\n");
    }

    return head;
}

TransactionNode* delete_transaction(TransactionNode* head, int position) {
    if (head == NULL) {
        printf("List is empty. Nothing to delete.\n\n");
        return head;
    }

    TransactionNode* current = head;
    int current_pos = 1;

    // Traverse until we hit the requested position
    while (current != NULL && current_pos < position) {
        current = current->next;
        current_pos++;
    }

    // Check if we went out of bounds
    if (current == NULL) {
        printf("Error: Invalid position. No transaction exists at position %d.\n\n", position);
        return head;
    }

    // Mark it so it stops counting towards the balance
    current->state = STATE_DELETED;
    printf("Transaction at position %d marked for deletion.\n", position);

    // Print the updated balance
    double balance = calculate_balance(head);
    printf("\nCurrent Balance: $%.2f\n", balance);
    if (balance >= 0) {
        printf("Budget Status: Within Budget\n\n");
    } else {
        printf("Budget Status: Over Budget!\n\n");
    }

    return head;
}

void save_and_cleanup(TransactionNode* head, const char* filename) {
    // Open the file in "w" mode to overwrite it
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Could not open file to save transactions.\n");
        return;
    }

    fprintf(file, "# Format: TYPE|DESCRIPTION|AMOUNT\n");
    fprintf(file, "# TYPE: INC (Income) or EXP (Expense)\n");
    fprintf(file, "# AMOUNT: Positive decimal number\n\n");

    TransactionNode* current = head;
    while (current != NULL) {
        // Only save it to the file if it wasn't deleted
        if (current->state != STATE_DELETED) {
            char* type_str;
            if (current->type == INC) {
                type_str = "INC";
            } else {
                type_str = "EXP";
            }
            
            // Write it using | 
            fprintf(file, "%s|%s|%.2f\n", type_str, current->description, current->amount);
        }

        // Free the memory as we step through the list
        TransactionNode* temp = current;
        current = current->next;
        free(temp);
    }

    fclose(file);
}