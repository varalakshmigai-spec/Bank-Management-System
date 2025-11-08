#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// Structure for bank account
struct account {
    int acc_no;
    char name[50];
    float balance;
};

// Global variables
struct account bank[MAX];
int count = 0;

// Function declarations
void load_accounts();
void save_all_accounts();
void display_accounts();
void create_account();
void deposit_money();
void withdraw_money();
void modify_account();
void delete_account();
void display_account();

int main() {
    int choice;
    load_accounts(); // Load old accounts from file at start

    if (count > 0) {
        printf("\nPreviously saved accounts loaded successfully!\n");
        display_accounts();
    }

    do {
        printf("\n\n====== BANK MANAGEMENT SYSTEM ======\n");
        printf("1. Create Account\n");
        printf("2. Display All Accounts\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Modify Account\n");
        printf("6. Delete Account\n");
        printf("7. display single account\n");
	printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline after scanf

        switch (choice) {
            case 1: create_account(); break;
            case 2: display_accounts(); break;
            case 3: deposit_money(); break;
            case 4: withdraw_money(); break;
            case 5: modify_account(); break;
            case 6: delete_account(); break;
	    case 7: display_account(); break;
            case 8:
                save_all_accounts(); // Save before exiting
                printf("\nAll data saved successfully. Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}

// Load accounts from text file
void load_accounts() {
    FILE *fp = fopen("details.txt", "r");
    if (fp == NULL) {
        printf("No previous records found. Starting new bank.\n");
        count = 0;
        return;
    }

    count = 0;
    while (fscanf(fp, "%d %s %f",&bank[count].acc_no,bank[count].name,&bank[count].balance) == 3) {
        count++;
        if (count >= MAX) break;
    }

    fclose(fp);
    printf("%d account(s) loaded from file.\n", count);
}

// Save all accounts into text file
void save_all_accounts() {
    FILE *fp = fopen("details.txt", "w");
    if (fp == NULL) {
        printf("Error saving file!\n");
        return;
    }
    fprintf(fp,"\n%-10s %-20s %-10s\n", "Acc.No", "Name", "Balance");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "\n%-10d %-20s %.2f\n",bank[i].acc_no,bank[i].name,bank[i].balance);
    }

    fclose(fp);
}

// Display all accounts
void display_accounts() {
    if (count == 0) {
        printf("No accounts to display!\n");
        return;
    }

    printf("\n%-10s %-20s %-10s\n", "Acc.No", "Name", "Balance");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-10d %-20s %.2f\n",
               bank[i].acc_no,
               bank[i].name,
               bank[i].balance);
    }
}

// Create a new account
void create_account() {
    if (count >= MAX) {
        printf("Bank storage full!\n");
        return;
    }

    struct account *ptr = &bank[count];

    printf("Enter Account Number: ");
    scanf("%d", &ptr->acc_no);
    getchar(); // clear newline

    // Check for duplicate account number
    for (int i = 0; i < count; i++) {
        if (bank[i].acc_no == ptr->acc_no) {
            printf("Account number already exists!\n");
            return;
        }
    }

    printf("Enter Name: ");
    gets(ptr->name);

    printf("Enter Initial Balance: ");
    scanf("%f", &ptr->balance);

    count++;
    save_all_accounts(); // Save immediately after creating
    printf("Account created successfully!\n");
}

// Deposit money
void deposit_money() {
    int acc;
    float amount;
    printf("Enter Account Number: ");
    scanf("%d", &acc);

    for (int i = 0; i < count; i++) {
        if (bank[i].acc_no == acc) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amount);
            bank[i].balance += amount;
            save_all_accounts();
            printf("Deposit successful! New balance: %.2f\n", bank[i].balance);
            return;
        }
    }
    printf("Account not found!\n");
}

// Withdraw money
void withdraw_money() {
    int acc;
    float amount;
    printf("Enter Account Number: ");
    scanf("%d", &acc);

    for (int i = 0; i < count; i++) {
        if (bank[i].acc_no == acc) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amount);
            if (amount > bank[i].balance) {
                printf("Insufficient balance!\n");
                return;
            }
            bank[i].balance -= amount;
            save_all_accounts();
            printf("Withdrawal successful! New balance: %.2f\n", bank[i].balance);
            return;
        }
    }
    printf("Account not found!\n");
}

// Modify account details
void modify_account() {
    int acc;
    printf("Enter Account Number to modify: ");
    scanf("%d", &acc);
    getchar();

    for (int i = 0; i < count; i++) {
        if (bank[i].acc_no == acc) {
	    printf("Enter new account:");
            scanf("%d",&bank[i].acc_no);
	    getchar();
            printf("Enter new name: ");
            gets(bank[i].name);
            printf("Enter new balance: ");
            scanf("%f", &bank[i].balance);
            save_all_accounts();
            printf("Account modified successfully!\n");
            return;
        }
    }
    printf("Account not found!\n");
}

// Display a single account
void display_account() {
    int num, found = 0;
    struct account *ptr;

    printf("Enter Account Number: ");
    scanf("%d", &num);

    for (ptr = bank; ptr < bank + count; ptr++) {
        if (ptr->acc_no == num) {
            printf("\nAccount Number: %d", ptr->acc_no);
            printf("\nName: %s", ptr->name);
            printf("\nBalance: %.2f\n", ptr->balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");
}

// Delete account
void delete_account() {
    int acc, found = 0;
    printf("Enter Account Number to delete: ");
    scanf("%d", &acc);

    for (int i = 0; i < count; i++) {
        if (bank[i].acc_no == acc) {
            for (int j = i; j < count - 1; j++) {
                bank[j] = bank[j + 1];
            }
            count--;
            save_all_accounts();
            found = 1;
            printf("Account deleted successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");
}

