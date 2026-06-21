#ifndef TRANSACTION_H
#define TRANSACTION_H

// State flags to track if a node is saved, new, inserted, or marked for deletion
typedef enum {
    STATE_SAVED,
    STATE_NEW,
    STATE_INSERTED,
    STATE_DELETED
} NodeState;

// Type of transaction
typedef enum {
    INC,
    EXP
} TransactionType;

// The Linked List Node
typedef struct TransactionNode {
    TransactionType type;
    char description[100];
    double amount;
    NodeState state;
    struct TransactionNode* next;
} TransactionNode;

// Function prototypes
struct TransactionNode* load_transactions(const char* filename);

void print_transactions(struct TransactionNode* head);
double calculate_balance(struct TransactionNode* head);

struct TransactionNode* add_transaction(struct TransactionNode* head, TransactionType type);
struct TransactionNode* delete_transaction(struct TransactionNode* head, int position);

void save_and_cleanup(struct TransactionNode* head, const char* filename);

#endif