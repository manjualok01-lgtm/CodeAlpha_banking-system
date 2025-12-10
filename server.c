#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define NAME_LEN 50

struct Account {
    int accNo;
    char name[NAME_LEN];
    float balance;
};

struct Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;

// Function declarations
void loadFromFile();
void saveToFile();
void createAccount();
void deposit();
void withdraw();
void balanceInquiry();
void clear_input_line();

int main(void) {
    int choice;

    loadFromFile();  // Load existing accounts from file

    while (1) {
        printf("\n====== BANK MANAGEMENT SYSTEM ======\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Balance Inquiry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number 1-5.\n");
            clear_input_line();
            continue;
        }

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: balanceInquiry(); break;
            case 5:
                printf("\nSaving accounts...\n");
                saveToFile();
                printf("Thank you for using our banking system!\n");
                return 0;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
}

/* Helper: remove leftover characters on the current input line */
void clear_input_line() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

/* ================== FILE HANDLING ================== */

void loadFromFile() {
    FILE *fp = fopen("accounts.txt", "r");
    if (!fp) {
        printf("No existing account file found. Starting fresh.\n");
        return;
    }

    totalAccounts = 0;

    while (fscanf(fp, "%d %s %f",
                  &accounts[totalAccounts].accNo,
                  accounts[totalAccounts].name,
                  &accounts[totalAccounts].balance) == 3)
    {
        totalAccounts++;
        if (totalAccounts >= MAX_ACCOUNTS) break;
    }

    fclose(fp);
    printf("%d accounts loaded from file.\n", totalAccounts);
}

void saveToFile() {
    FILE *fp = fopen("accounts.txt", "w");
    if (!fp) {
        printf("Error saving accounts to file!\n");
        return;
    }

    for (int i = 0; i < totalAccounts; i++) {
        fprintf(fp, "%d %s %.2f\n",
                accounts[i].accNo,
                accounts[i].name,
                accounts[i].balance);
    }

    fclose(fp);
}

/* ================== BANK FUNCTIONS ================== */

void createAccount() {
    if (totalAccounts >= MAX_ACCOUNTS) {
        printf("Cannot create more accounts. Limit reached.\n");
        return;
    }

    struct Account acc;
    printf("\n--- Create New Account ---\n");

    printf("Enter account number: ");
    if (scanf("%d", &acc.accNo) != 1) {
        printf("Invalid account number.\n");
        clear_input_line();
        return;
    }
    clear_input_line();

    // Check duplicates
    for (int i = 0; i < totalAccounts; ++i) {
        if (accounts[i].accNo == acc.accNo) {
            printf("Account with number %d already exists.\n", acc.accNo);
            return;
        }
    }

    printf("Enter account holder name: ");
    if (fgets(acc.name, NAME_LEN, stdin) == NULL) {
        printf("Input error.\n");
        return;
    }
    acc.name[strcspn(acc.name, "\n")] = '\0';  // remove newline

    printf("Enter initial balance: ");
    if (scanf("%f", &acc.balance) != 1) {
        printf("Invalid amount.\n");
        clear_input_line();
        return;
    }
    clear_input_line();

    accounts[totalAccounts++] = acc;
    saveToFile(); // Save instantly
    printf("\nAccount created successfully!\n");
}

void deposit() {
    int accNo;
    float amount;
    printf("\n--- Deposit Amount ---\n");
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) {
        printf("Invalid input.\n");
        clear_input_line();
        return;
    }

    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accNo == accNo) {
            printf("Enter amount to deposit: ");
            if (scanf("%f", &amount) != 1 || amount <= 0) {
                printf("Invalid amount.\n");
                clear_input_line();
                return;
            }
            accounts[i].balance += amount;
            saveToFile();  // Save instantly
            printf("Amount deposited! New balance: %.2f\n", accounts[i].balance);
            clear_input_line();
            return;
        }
    }

    printf("Account not found!\n");
    clear_input_line();
}

void withdraw() {
    int accNo;
    float amount;
    printf("\n--- Withdrawal ---\n");
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) {
        printf("Invalid input.\n");
        clear_input_line();
        return;
    }

    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accNo == accNo) {
            printf("Enter amount to withdraw: ");
            if (scanf("%f", &amount) != 1 || amount <= 0) {
                printf("Invalid amount.\n");
                clear_input_line();
                return;
            }

            if (amount > accounts[i].balance) {
                printf("Insufficient balance! Current balance: %.2f\n", accounts[i].balance);
            } else {
                accounts[i].balance -= amount;
                saveToFile();  // Save instantly
                printf("Withdrawal successful! Remaining balance: %.2f\n", accounts[i].balance);
            }
            clear_input_line();
            return;
        }
    }

    printf("Account not found!\n");
    clear_input_line();
}

void balanceInquiry() {
    int accNo;
    printf("\n--- Balance Inquiry ---\n");
    printf("Enter account number: ");
    if (scanf("%d", &accNo) != 1) {
        printf("Invalid input.\n");
        clear_input_line();
        return;
    }

    for (int i = 0; i < totalAccounts; i++) {
        if (accounts[i].accNo == accNo) {
            printf("\nAccount Holder: %s\n", accounts[i].name);
            printf("Current Balance: %.2f\n", accounts[i].balance);
            clear_input_line();
            return;
        }
    }
    printf("Account not found!\n");
    clear_input_line();
}
