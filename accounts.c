#include "banking.h"
#include <stdlib.h>
#include <string.h>

static int generate_account_number(void)
{
    int highest = 100000;
    Customer *temp = head;

    while (temp != NULL) {
        if (temp->account_no >= highest) {
            highest = temp->account_no + 1;
        }
        temp = temp->next;
    }
    return highest;
}

static Customer *find_account(int account_no)
{
    Customer *temp = head;

    while (temp != NULL) {
        if (temp->account_no == account_no) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

Customer *login_customer(void)
{
    int account_no, pin;
    Customer *customer;

    if (head == NULL) {
        printf("No accounts are available.\n");
        return NULL;
    }

    account_no = read_int("Enter account number: ");
    pin = read_int("Enter 4-digit PIN: ");

    customer = find_account(account_no);

    if (customer == NULL || customer->pin != pin) {
        printf("Invalid account number or PIN.\n");
        return NULL;
    }

    return customer;
}

void create_account(void)
{
    Customer *customer, *temp;
    char choice;

    customer = (Customer *)calloc(1, sizeof(Customer));
    if (customer == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    customer->account_no = generate_account_number();
    customer->pin = 1000 + rand() % 9000;

    read_line("Enter customer name: ", customer->name, NAME_SIZE);
    while (customer->name[0] == '\0') {
        printf("Name cannot be empty.\n");
        read_line("Enter customer name: ", customer->name, NAME_SIZE);
    }

    read_line("Enter address: ", customer->address, ADDRESS_SIZE);
    read_line("Enter phone number: ", customer->phone, PHONE_SIZE);
    read_line("Enter email: ", customer->email, EMAIL_SIZE);
    read_line("Enter date of birth (DD-MM-YYYY): ", customer->dob, DATE_SIZE);

    do {
        read_line("Account type (Savings/Current): ", customer->account_type, TYPE_SIZE);
        if (strcmp(customer->account_type, "Savings") != 0 &&
            strcmp(customer->account_type, "savings") != 0 &&
            strcmp(customer->account_type, "Current") != 0 &&
            strcmp(customer->account_type, "current") != 0) {
            printf("Enter Savings or Current.\n");
        } else {
            break;
        }
    } while (1);

    customer->balance = OPENING_BALANCE;
    get_current_date(customer->opening_date, DATE_SIZE);

    if (head == NULL) {
        head = customer;
    } else {
        temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = customer;
    }

    add_transaction(customer, "Opening", OPENING_BALANCE);

    printf("\nAccount created successfully!\n");
    printf("Account number : %d\n", customer->account_no);
    printf("PIN            : %04d\n", customer->pin);
    printf("Opening balance: Rs. %.2f\n", customer->balance);
    printf("Please remember your PIN. It will not be displayed again.\n");

    (void)choice;
}

void update_account(void)
{
    Customer *customer;
    int choice;

    customer = login_customer();
    if (customer == NULL) return;

    do {
        printf("\n--- UPDATE ACCOUNT ---\n");
        printf("1. Name\n2. Address\n3. Phone\n4. Email\n");
        printf("5. Date of birth\n6. Account type\n0. Back\n");

        choice = read_int("Enter choice: ");

        switch (choice) {
            case 1:
                read_line("Enter new name: ", customer->name, NAME_SIZE);
                break;
            case 2:
                read_line("Enter new address: ", customer->address, ADDRESS_SIZE);
                break;
            case 3:
                read_line("Enter new phone: ", customer->phone, PHONE_SIZE);
                break;
            case 4:
                read_line("Enter new email: ", customer->email, EMAIL_SIZE);
                break;
            case 5:
                read_line("Enter new DOB: ", customer->dob, DATE_SIZE);
                break;
            case 6:
                read_line("Enter account type (Savings/Current): ",
                          customer->account_type, TYPE_SIZE);
                break;
            case 0:
                break;
            default:
                printf("Invalid choice.\n");
        }

        if (choice >= 1 && choice <= 6) {
            printf("Account details updated.\n");
        }
    } while (choice != 0);
}

void delete_account(void)
{
    Customer *customer, *previous = NULL, *current;
    int account_no, pin;
    char confirm[10];

    if (head == NULL) {
        printf("No accounts are available.\n");
        return;
    }

    account_no = read_int("Enter account number: ");
    pin = read_int("Enter PIN: ");

    current = head;
    while (current != NULL) {
        if (current->account_no == account_no && current->pin == pin) break;
        previous = current;
        current = current->next;
    }

    if (current == NULL) {
        printf("Invalid account number or PIN.\n");
        return;
    }

    read_line("Are you sure you want to delete? (yes/no): ", confirm, sizeof(confirm));
    if (strcmp(confirm, "yes") != 0 && strcmp(confirm, "YES") != 0) {
        printf("Deletion cancelled.\n");
        return;
    }

    customer = current;
    if (previous == NULL) {
        head = current->next;
    } else {
        previous->next = current->next;
    }

    {
        Transaction *t = customer->history;
        while (t != NULL) {
            Transaction *next = t->next;
            free(t);
            t = next;
        }
    }

    free(customer);
    printf("Account deleted successfully.\n");
}

void view_account(void)
{
    Customer *customer = login_customer();
    if (customer == NULL) return;

    printf("\n--------- ACCOUNT DETAILS ---------\n");
    printf("Account number : %d\n", customer->account_no);
    printf("Name           : %s\n", customer->name);
    printf("Address        : %s\n", customer->address);
    printf("Phone          : %s\n", customer->phone);
    printf("Email          : %s\n", customer->email);
    printf("Account type   : %s\n", customer->account_type);
    printf("Date of birth  : %s\n", customer->dob);
    printf("Opening date   : %s\n", customer->opening_date);
    printf("Balance        : Rs. %.2f\n", customer->balance);
}

void view_all_accounts(void)
{
    Customer *temp = head;
    int count = 0;

    if (temp == NULL) {
        printf("No accounts found.\n");
        return;
    }

    printf("\n%-12s %-22s %-12s %-12s\n",
           "Account No", "Name", "Type", "Balance");
    printf("--------------------------------------------------------------\n");

    while (temp != NULL) {
        printf("%-12d %-22s %-12s Rs. %.2f\n",
               temp->account_no, temp->name,
               temp->account_type, temp->balance);
        count++;
        temp = temp->next;
    }

    printf("\nTotal accounts: %d\n", count);
}
                 
