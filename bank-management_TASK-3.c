#include <stdio.h>
#include <string.h>

#define FILENAME "accounts.dat"

// struct to hold one bank account
// keeping it simple - account number, holder name, and balance
struct Account {
    int accNo;
    char name[50];
    double balance;
};

// ---------- function prototypes ----------
void createAccount();
void deposit();
void withdraw();
void checkBalance();
int findAccount(int accNo, struct Account *acc, long *position);

int main(void) {

    int choice;

    do {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Balance Enquiry\n");
        printf("5. Exit\n");
        printf("===========================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                deposit();
                break;
            case 3:
                withdraw();
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                printf("Thank you for using the bank system. Goodbye.\n");
                break;
            default:
                printf("Invalid choice. Please select between 1-5.\n");
                break;
        }

    } while (choice != 5);

    return 0;
}

// ---------- create a new account ----------
void createAccount() {

    struct Account acc;
    FILE *fp = fopen(FILENAME, "ab");  // append binary - adds new account at the end

    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Account Holder Name: ");
    scanf(" %[^\n]", acc.name);   // %[^\n] reads full name including spaces

    printf("Enter Initial Deposit Amount: ");
    scanf("%lf", &acc.balance);

    // write the whole struct to file as raw bytes
    fwrite(&acc, sizeof(struct Account), 1, fp);

    fclose(fp);
    printf("Account created successfully.\n");
}

// ---------- helper function ----------
// searches the file for a given account number
// if found, fills acc with that account's data and position with its byte offset in the file
// returns 1 if found, 0 if not found
int findAccount(int accNo, struct Account *acc, long *position) {

    FILE *fp = fopen(FILENAME, "rb");
    if (fp == NULL) {
        return 0;  // file doesn't exist yet, so account can't exist either
    }

    while (fread(acc, sizeof(struct Account), 1, fp) == 1) {
        if (acc->accNo == accNo) {
            *position = ftell(fp) - sizeof(struct Account);  // remember where this record starts
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// ---------- deposit money ----------
void deposit() {

    struct Account acc;
    long position;
    int accNo;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    if (!findAccount(accNo, &acc, &position)) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter amount to deposit: ");
    scanf("%lf", &amount);

    if (amount <= 0) {
        printf("Deposit amount must be positive.\n");
        return;
    }

    acc.balance += amount;

    // open in r+b so we can write to a specific spot without erasing the rest of the file
    FILE *fp = fopen(FILENAME, "rb+");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fseek(fp, position, SEEK_SET);          // jump to where this account's record starts
    fwrite(&acc, sizeof(struct Account), 1, fp);  // overwrite it with updated balance
    fclose(fp);

    printf("Deposit successful. New balance: %.2f\n", acc.balance);
}

// ---------- withdraw money ----------
void withdraw() {

    struct Account acc;
    long position;
    int accNo;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    if (!findAccount(accNo, &acc, &position)) {
        printf("Account not found.\n");
        return;
    }

    printf("Enter amount to withdraw: ");
    scanf("%lf", &amount);

    if (amount <= 0) {
        printf("Withdrawal amount must be positive.\n");
        return;
    }

    if (amount > acc.balance) {
        printf("Insufficient balance. Current balance: %.2f\n", acc.balance);
        return;
    }

    acc.balance -= amount;

    FILE *fp = fopen(FILENAME, "rb+");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return;
    }

    fseek(fp, position, SEEK_SET);
    fwrite(&acc, sizeof(struct Account), 1, fp);
    fclose(fp);

    printf("Withdrawal successful. New balance: %.2f\n", acc.balance);
}

// ---------- check balance ----------
void checkBalance() {

    struct Account acc;
    long position;
    int accNo;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    if (!findAccount(accNo, &acc, &position)) {
        printf("Account not found.\n");
        return;
    }

    printf("Account Holder: %s\n", acc.name);
    printf("Current Balance: %.2f\n", acc.balance);
}
