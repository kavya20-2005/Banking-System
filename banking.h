#ifndef BANKING_H
#define BANKING_H

#include <stdio.h>

#define NAME_SIZE 50
#define ADDRESS_SIZE 100
#define PHONE_SIZE 20
#define EMAIL_SIZE 60
#define TYPE_SIZE 12
#define DATE_SIZE 30
#define DATA_FILE "bank_data.dat"
#define OPENING_BALANCE 1000.0

typedef struct Transaction {
    int transaction_id;
    char type[TYPE_SIZE];
    double amount;
    double balance_after;
    char date[DATE_SIZE];
    struct Transaction *next;
} Transaction;

typedef struct Customer {
    int account_no;
    int pin;
    char name[NAME_SIZE];
    char address[ADDRESS_SIZE];
    char phone[PHONE_SIZE];
    char email[EMAIL_SIZE];
    char account_type[TYPE_SIZE];
    char dob[DATE_SIZE];
    char opening_date[DATE_SIZE];
    double balance;
    Transaction *history;
    struct Customer *next;
} Customer;

extern Customer *head;
extern int next_transaction_id;

void read_line(const char *prompt, char *buffer, int size);
int read_int(const char *prompt);
double read_amount(const char *prompt);
void get_current_date(char *buffer, int size);

void create_account(void);
Customer *login_customer(void);
void update_account(void);
void delete_account(void);
void view_account(void);
void view_all_accounts(void);

void deposit_money(void);
void withdraw_money(void);
void view_transaction_history(void);
void add_transaction(Customer *customer, const char *type, double amount);

void save_data(void);
void load_data(void);
void free_all_data(void);

#endif
