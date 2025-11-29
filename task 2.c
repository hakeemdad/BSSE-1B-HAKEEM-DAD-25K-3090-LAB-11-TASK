#include <stdio.h>
#include <string.h>

struct Transaction {
    char type[20];
    char date[20];
};

struct BankAccount {
    char name[50];
    char accountType[20];
    float balance;

    float minBalance;
    float interestRate;

    char creationDate[20];
    char lastTransactionDate[20];

    struct Transaction history[10];
    int transactionCount;
};

// Function 1: Takes input from user
struct BankAccount inputAccount() {
    struct BankAccount acc;

    printf("Enter Account Holder Name: ");
    fgets(acc.name, sizeof(acc.name), stdin);

    printf("Enter Account Type (Savings/Current/Fixed): ");
    fgets(acc.accountType, sizeof(acc.accountType), stdin);
    acc.accountType[strcspn(acc.accountType, "\n")] = '\0';

    // Set min balance & interest rate
    if(strcmp(acc.accountType, "Savings") == 0) {
        acc.minBalance = 1000;
        acc.interestRate = 4;
    }
    else if(strcmp(acc.accountType, "Current") == 0) {
        acc.minBalance = 5000;
        acc.interestRate = 0;
    }
    else if(strcmp(acc.accountType, "Fixed") == 0) {
        acc.minBalance = 10000;
        acc.interestRate = 7;
    }
    else {
        printf("Invalid type, setting Savings as default.\n");
        strcpy(acc.accountType, "Savings");
        acc.minBalance = 1000;
        acc.interestRate = 4;
    }

    acc.balance = acc.minBalance;

    printf("Enter Account Creation Date: ");
    fgets(acc.creationDate, sizeof(acc.creationDate), stdin);

    acc.transactionCount = 0;

    return acc;   // returning full structure
}

// Function 2: Make a transaction (NO POINTERS)
struct BankAccount makeTransaction(struct BankAccount acc) {
    int choice;
    printf("\n1. Deposit\n2. Withdraw\nChoose: ");
    scanf("%d", &choice);
    getchar();

    float amount;
    printf("Enter Amount: ");
    scanf("%f", &amount);
    getchar();

    printf("Enter Transaction Date: ");
    fgets(acc.lastTransactionDate, sizeof(acc.lastTransactionDate), stdin);

    if (choice == 1) {
        acc.balance += amount;

        strcpy(acc.history[acc.transactionCount].type, "Deposit");
        strcpy(acc.history[acc.transactionCount].date, acc.lastTransactionDate);
    }
    else if (choice == 2) {
        if (acc.balance - amount >= acc.minBalance) {
            acc.balance -= amount;

            strcpy(acc.history[acc.transactionCount].type, "Withdrawal");
            strcpy(acc.history[acc.transactionCount].date, acc.lastTransactionDate);
        }
        else {
            printf("? Cannot withdraw! Minimum balance rule.\n");
            return acc;
        }
    }

    acc.transactionCount++;
    printf("? Transaction Successful!\n");
    return acc;
}

// Function 3: Display account details
void displayAccount(struct BankAccount acc) {
	int i;
    printf("\n----- ACCOUNT DETAILS -----\n");
    printf("Name: %s", acc.name);
    printf("Account Type: %s\n", acc.accountType);
    printf("Balance: %.2f\n", acc.balance);
    printf("Minimum Balance: %.2f\n", acc.minBalance);
    printf("Interest Rate: %.2f%%\n", acc.interestRate);
    printf("Created On: %s", acc.creationDate);
    printf("Last Transaction Date: %s", acc.lastTransactionDate);

    printf("\n--- Transaction History ---\n");
    for (i = 0; i < acc.transactionCount; i++) {
        printf("%d. %s on %s", i + 1, acc.history[i].type, acc.history[i].date);
    }
}

int main() {
    struct BankAccount acc;

    acc = inputAccount(); // NO POINTERS

    int option;

    do {
        printf("\nMenu:\n1. Make Transaction\n2. Display Account\n3. Exit\nChoose: ");
        scanf("%d", &option);
        getchar();

        if (option == 1)
            acc = makeTransaction(acc);   // NO POINTERS
        else if (option == 2)
            displayAccount(acc);

    } while (option != 3);

    return 0;
}

