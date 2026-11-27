#include "banking.h"
#include <stdlib.h>
#include <string.h>

#define FILE_MARKER "BANKSYS1"

void save_data(void)
{
    FILE *fp;
    Customer *customer;
    int customer_count = 0;

    fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("Unable to open data file for saving.\n");
        return;
    }

    customer = head;
    while (customer != NULL) {
        customer_count++;
        customer = customer->next;
    }

    if (fwrite(FILE_MARKER, sizeof(FILE_MARKER), 1, fp) != 1 ||
        fwrite(&customer_count, sizeof(customer_count), 1, fp) != 1) {
        printf("Error while saving data.\n");
        fclose(fp);
        return;
    }

    customer = head;
    while (customer != NULL) {
        Customer copy = *customer;
        Transaction *t;
        int transaction_count = 0;

        copy.next = NULL;
        copy.history = NULL;

        for (t = customer->history; t != NULL; t = t->next) {
            transaction_count++;
        }

        if (fwrite(&copy, sizeof(copy), 1, fp) != 1 ||
            fwrite(&transaction_count, sizeof(transaction_count), 1, fp) != 1) {
            printf("Error while saving account data.\n");
            fclose(fp);
            return;
        }

        for (t = customer->history; t != NULL; t = t->next) {
            Transaction transaction_copy = *t;
            transaction_copy.next = NULL;

            if (fwrite(&transaction_copy, sizeof(transaction_copy), 1, fp) != 1) {
                printf("Error while saving transaction data.\n");
                fclose(fp);
                return;
            }
        }

        customer = customer->next;
    }

    fclose(fp);
    printf("Data saved successfully.\n");
}

void load_data(void)
{
    FILE *fp;
    char marker[sizeof(FILE_MARKER)];
    int customer_count, i;

    fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        return;
    }

    if (fread(marker, sizeof(marker), 1, fp) != 1 ||
        strcmp(marker, FILE_MARKER) != 0 ||
        fread(&customer_count, sizeof(customer_count), 1, fp) != 1 ||
        customer_count < 0 || customer_count > 100000) {
        printf("Invalid data file. Starting with an empty bank database.\n");
        fclose(fp);
        return;
    }

    for (i = 0; i < customer_count; i++) {
        Customer *customer = (Customer *)calloc(1, sizeof(Customer));
        Customer saved;
        int transaction_count, j;
        Transaction **tail;

        if (customer == NULL ||
            fread(&saved, sizeof(saved), 1, fp) != 1 ||
            fread(&transaction_count, sizeof(transaction_count), 1, fp) != 1 ||
            transaction_count < 0 || transaction_count > 100000) {
            free(customer);
            printf("Data file is incomplete. Loaded records may be unavailable.\n");
            break;
        }

        *customer = saved;
        customer->next = NULL;
        customer->history = NULL;
        tail = &customer->history;

        for (j = 0; j < transaction_count; j++) {
            Transaction saved_transaction;
            Transaction *transaction =
                (Transaction *)calloc(1, sizeof(Transaction));

            if (transaction == NULL ||
                fread(&saved_transaction, sizeof(saved_transaction), 1, fp) != 1) {
                free(transaction);
                printf("Transaction data is incomplete.\n");
                break;
            }

            *transaction = saved_transaction;
            transaction->next = NULL;
            *tail = transaction;
            tail = &transaction->next;

            if (transaction->transaction_id >= next_transaction_id) {
                next_transaction_id = transaction->transaction_id + 1;
            }
        }

        if (head == NULL) {
            head = customer;
        } else {
            Customer *last = head;
            while (last->next != NULL) last = last->next;
            last->next = customer;
        }
    }

    fclose(fp);
}

void free_all_data(void)
{
    Customer *customer = head;

    while (customer != NULL) {
        Customer *next_customer = customer->next;
        Transaction *transaction = customer->history;

        while (transaction != NULL) {
            Transaction *next_transaction = transaction->next;
            free(transaction);
            transaction = next_transaction;
        }

        free(customer);
        customer = next_customer;
    }

    head = NULL;
}
