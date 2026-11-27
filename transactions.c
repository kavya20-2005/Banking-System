#include "banking.h"
#include <stdlib.h>
#include <string.h>

int next_transaction_id = 1;

void add_transaction(Customer *customer, const char *type, double amount)
{
    Transaction *transaction, *temp;

    transaction = (Transaction *)calloc(1, sizeof(Transaction));
    if (transaction == NULL) {
        printf("Could not create transaction record.\n");
        return;
    }

    transaction->transaction_id = next_transaction_id++;
    strncpy(transaction->type, type, TYPE_SIZE - 1);
    transaction->amount = amount;
    transaction->balance_after = customer->balance;
    get_current_date(transaction->date, DATE_SIZE);

    if (customer->history == NULL) {
        customer->history = transaction;
    } else {
        temp = customer->history;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = transaction;
    }
}

static void perform_transaction(const char *type)
{
    Customer *customer = login_customer();
    double amount;

    if (customer == NULL) return;

    amount = read_amount("Enter amount: ");

    if (strcmp(type, "Withdraw") == 0) {
        if (amount > customer->balance) {
            printf("Insufficient balance.\n");
            return;
        }
        customer->balance -= amount;
    } else {
        customer->balance += amount;
    }

    add_transaction(customer, type, amount);
    printf("%s successful.\n", type);
    printf("Available balance: Rs. %.2f\n", customer->balance);
}

void deposit_money(void)
{
    perform_transaction("Deposit");
}

void withdraw_money(void)
{
    perform_transaction("Withdraw");
}

void view_transaction_history(void)
{
    Customer *customer = login_customer();
    Transaction *temp;

    if (customer == NULL) return;

    temp = customer->history;
    if (temp == NULL) {
        printf("No transaction history.\n");
        return;
    }

    printf("\n%-8s %-12s %-12s %-15s %-22s\n",
           "ID", "Type", "Amount", "Balance", "Date");
    printf("--------------------------------------------------------------------------\n");

    while (temp != NULL) {
        printf("%-8d %-12s Rs.%-9.2f Rs.%-12.2f %-22s\n",
               temp->transaction_id, temp->type, temp->amount,
               temp->balance_after, temp->date);
        temp = temp->next;
    }
}
