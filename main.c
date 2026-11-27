#include "banking.h"
#include <stdlib.h>
#include <time.h>

Customer *head = NULL;

static void show_menu(void)
{
    printf("\n========== BANKING MANAGEMENT SYSTEM ==========\n");
    printf("1. Create new account\n");
    printf("2. Update account details\n");
    printf("3. Delete account\n");
    printf("4. View an account\n");
    printf("5. Deposit money\n");
    printf("6. Withdraw money\n");
    printf("7. View all accounts\n");
    printf("8. Transaction history\n");
    printf("9. Save\n");
    printf("0. Exit\n");
    printf("================================================\n");
}

int main(void)
{
    int choice;

    srand((unsigned int)time(NULL));
    load_data();

    do {
        show_menu();
        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1: create_account(); break;
            case 2: update_account(); break;
            case 3: delete_account(); break;
            case 4: view_account(); break;
            case 5: deposit_money(); break;
            case 6: withdraw_money(); break;
            case 7: view_all_accounts(); break;
            case 8: view_transaction_history(); break;
            case 9: save_data(); break;
            case 0:
                save_data();
                printf("Thank you for using the Banking System.\n");
                break;
            default:
                printf("Invalid choice. Please select 0 to 9.\n");
        }
    } while (choice != 0);

    free_all_data();
    return 0;
}
