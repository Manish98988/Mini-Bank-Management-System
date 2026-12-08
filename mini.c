#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 50
#define MAX_TRANSACTIONS 500

#define ACCOUNT_FILE "accounts.dat"
#define TRANSACTION_FILE "transactions.dat"

struct Account
{
    int accountNumber;
    char name[50];
    char phone[20];
    char email[60];
    int pin;
    float balance;
};

struct Transaction
{
    int accountNumber;
    char type[30];
    float amount;
    float balanceAfter;
    int otherAccount;
    char dateTime[30];
};

struct Account accounts[MAX_ACCOUNTS];
struct Transaction transactions[MAX_TRANSACTIONS];

int accountCount = 0;
int transactionCount = 0;


/* Function Declarations */

void loadAccounts();
void saveAccounts();

void loadTransactions();
void saveTransactions();

void getDateTime(char dateTime[]);

int findAccount(int accountNumber);

void createAccount();
int login();

void checkBalance(int index);
void depositMoney(int index);
void withdrawMoney(int index);
void transferMoney(int index);

void showTransactions(int index);
void bankStatement(int index);
void accountSummary(int index);

void changePin(int index);
void displayProfile(int index);

void addTransaction(int accountNumber,
                    const char type[],
                    float amount,
                    float balanceAfter,
                    int otherAccount);

void userMenu(int index);

void clearInputBuffer();


/* Main Function */

int main()
{
    int choice;
    int loggedInAccount;

    loadAccounts();
    loadTransactions();

    while (1)
    {
        printf("\n\n");
        printf("===============================================\n");
        printf("           MINI BANK MANAGEMENT SYSTEM         \n");
        printf("===============================================\n");
        printf("1. Create New Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("-----------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAccount();
                break;

            case 2:
                loggedInAccount = login();

                if (loggedInAccount != -1)
                {
                    userMenu(loggedInAccount);
                }
                break;

            case 3:
                printf("\nThank you for using Mini Bank System!\n");
                printf("Goodbye!\n");
                return 0;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}


/* Clear Input Buffer */

void clearInputBuffer()
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}


/* Load Accounts From File */

void loadAccounts()
{
    FILE *file;

    file = fopen(ACCOUNT_FILE, "rb");

    if (file == NULL)
    {
        accountCount = 0;
        return;
    }

    fread(&accountCount, sizeof(int), 1, file);

    if (accountCount > MAX_ACCOUNTS)
    {
        accountCount = MAX_ACCOUNTS;
    }

    fread(accounts,
          sizeof(struct Account),
          accountCount,
          file);

    fclose(file);
}


/* Save Accounts To File */

void saveAccounts()
{
    FILE *file;

    file = fopen(ACCOUNT_FILE, "wb");

    if (file == NULL)
    {
        printf("\nError saving account data!\n");
        return;
    }

    fwrite(&accountCount, sizeof(int), 1, file);

    fwrite(accounts,
           sizeof(struct Account),
           accountCount,
           file);

    fclose(file);
}


/* Load Transactions */

void loadTransactions()
{
    FILE *file;

    file = fopen(TRANSACTION_FILE, "rb");

    if (file == NULL)
    {
        transactionCount = 0;
        return;
    }

    fread(&transactionCount, sizeof(int), 1, file);

    if (transactionCount > MAX_TRANSACTIONS)
    {
        transactionCount = MAX_TRANSACTIONS;
    }

    fread(transactions,
          sizeof(struct Transaction),
          transactionCount,
          file);

    fclose(file);
}


/* Save Transactions */

void saveTransactions()
{
    FILE *file;

    file = fopen(TRANSACTION_FILE, "wb");

    if (file == NULL)
    {
        printf("\nError saving transaction data!\n");
        return;
    }

    fwrite(&transactionCount, sizeof(int), 1, file);

    fwrite(transactions,
           sizeof(struct Transaction),
           transactionCount,
           file);

    fclose(file);
}


/* Get Current Date And Time */

void getDateTime(char dateTime[])
{
    time_t currentTime;
    struct tm *timeInfo;

    time(&currentTime);

    timeInfo = localtime(&currentTime);

    strftime(dateTime,
             30,
             "%d-%m-%Y %H:%M:%S",
             timeInfo);
}


/* Find Account */

int findAccount(int accountNumber)
{
    int i;

    for (i = 0; i < accountCount; i++)
    {
        if (accounts[i].accountNumber == accountNumber)
        {
            return i;
        }
    }

    return -1;
}


/* Create New Account */

void createAccount()
{
    int accountNumber;
    int pin;
    int confirmPin;
    float initialDeposit;

    if (accountCount >= MAX_ACCOUNTS)
    {
        printf("\nBank account limit reached!\n");
        return;
    }

    printf("\n===============================================\n");
    printf("              CREATE NEW ACCOUNT              \n");
    printf("===============================================\n");

    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    if (findAccount(accountNumber) != -1)
    {
        printf("\nAccount number already exists!\n");
        return;
    }

    accounts[accountCount].accountNumber = accountNumber;

    clearInputBuffer();

    printf("Enter full name: ");
    fgets(accounts[accountCount].name,
          sizeof(accounts[accountCount].name),
          stdin);

    accounts[accountCount].name[
        strcspn(accounts[accountCount].name, "\n")
    ] = '\0';

    printf("Enter phone number: ");
    fgets(accounts[accountCount].phone,
          sizeof(accounts[accountCount].phone),
          stdin);

    accounts[accountCount].phone[
        strcspn(accounts[accountCount].phone, "\n")
    ] = '\0';

    printf("Enter email: ");
    fgets(accounts[accountCount].email,
          sizeof(accounts[accountCount].email),
          stdin);

    accounts[accountCount].email[
        strcspn(accounts[accountCount].email, "\n")
    ] = '\0';

    printf("Create 4-digit PIN: ");
    scanf("%d", &pin);

    if (pin < 1000 || pin > 9999)
    {
        printf("\nPIN must contain exactly 4 digits.\n");
        return;
    }

    printf("Confirm PIN: ");
    scanf("%d", &confirmPin);

    if (pin != confirmPin)
    {
        printf("\nPIN confirmation failed!\n");
        return;
    }

    printf("Enter initial deposit: INR ");
    scanf("%f", &initialDeposit);

    if (initialDeposit < 0)
    {
        printf("\nInvalid deposit amount!\n");
        return;
    }

    accounts[accountCount].pin = pin;
    accounts[accountCount].balance = initialDeposit;

    accountCount++;

    saveAccounts();

    if (initialDeposit > 0)
    {
        addTransaction(accountNumber,
                       "INITIAL DEPOSIT",
                       initialDeposit,
                       initialDeposit,
                       0);
    }

    printf("\n===============================================\n");
    printf("        ACCOUNT CREATED SUCCESSFULLY          \n");
    printf("===============================================\n");
    printf("Account Number : %d\n", accountNumber);
    printf("Name           : %s\n", accounts[accountCount - 1].name);
    printf("Balance        : INR %.2f\n",
           accounts[accountCount - 1].balance);
    printf("===============================================\n");
}


/* Login */

int login()
{
    int accountNumber;
    int pin;
    int index;
    int attempts;

    printf("\n===============================================\n");
    printf("                    LOGIN                     \n");
    printf("===============================================\n");

    printf("Enter account number: ");
    scanf("%d", &accountNumber);

    index = findAccount(accountNumber);

    if (index == -1)
    {
        printf("\nAccount not found!\n");
        return -1;
    }

    for (attempts = 1; attempts <= 3; attempts++)
    {
        printf("Enter PIN: ");
        scanf("%d", &pin);

        if (pin == accounts[index].pin)
        {
            printf("\nLogin successful!\n");
            printf("Welcome, %s!\n",
                   accounts[index].name);

            return index;
        }

        printf("\nIncorrect PIN!\n");
        printf("Attempts remaining: %d\n",
               3 - attempts);
    }

    printf("\nToo many incorrect attempts.\n");
    printf("Login failed.\n");

    return -1;
}


/* Add Transaction */

void addTransaction(int accountNumber,
                    const char type[],
                    float amount,
                    float balanceAfter,
                    int otherAccount)
{
    if (transactionCount >= MAX_TRANSACTIONS)
    {
        printf("\nTransaction storage is full!\n");
        return;
    }

    transactions[transactionCount].accountNumber =
        accountNumber;

    strcpy(transactions[transactionCount].type, type);

    transactions[transactionCount].amount = amount;

    transactions[transactionCount].balanceAfter =
        balanceAfter;

    transactions[transactionCount].otherAccount =
        otherAccount;

    getDateTime(
        transactions[transactionCount].dateTime
    );

    transactionCount++;

    saveTransactions();
}


/* User Menu */

void userMenu(int index)
{
    int choice;

    while (1)
    {
        printf("\n\n");
        printf("===============================================\n");
        printf("                ACCOUNT MENU                  \n");
        printf("===============================================\n");
        printf("Welcome, %s\n", accounts[index].name);
        printf("-----------------------------------------------\n");

        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transfer Money\n");
        printf("5. Transaction History\n");
        printf("6. Bank Statement\n");
        printf("7. Account Summary\n");
        printf("8. View Profile\n");
        printf("9. Change PIN\n");
        printf("10. Logout\n");

        printf("-----------------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                checkBalance(index);
                break;

            case 2:
                depositMoney(index);
                break;

            case 3:
                withdrawMoney(index);
                break;

            case 4:
                transferMoney(index);
                break;

            case 5:
                showTransactions(index);
                break;

            case 6:
                bankStatement(index);
                break;

            case 7:
                accountSummary(index);
                break;

            case 8:
                displayProfile(index);
                break;

            case 9:
                changePin(index);
                break;

            case 10:
                printf("\nLogging out...\n");
                printf("Thank you, %s!\n",
                       accounts[index].name);
                return;

            default:
                printf("\nInvalid choice!\n");
        }
    }
}


/* Check Balance */

void checkBalance(int index)
{
    printf("\n===============================================\n");
    printf("                ACCOUNT BALANCE               \n");
    printf("===============================================\n");

    printf("Account Number : %d\n",
           accounts[index].accountNumber);

    printf("Account Holder : %s\n",
           accounts[index].name);

    printf("Current Balance: INR %.2f\n",
           accounts[index].balance);

    printf("===============================================\n");
}


/* Deposit Money */

void depositMoney(int index)
{
    float amount;

    printf("\n===============================================\n");
    printf("                 DEPOSIT MONEY                \n");
    printf("===============================================\n");

    printf("Enter amount to deposit: INR ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid amount!\n");
        return;
    }

    accounts[index].balance += amount;

    saveAccounts();

    addTransaction(
        accounts[index].accountNumber,
        "DEPOSIT",
        amount,
        accounts[index].balance,
        0
    );

    printf("\nDeposit successful!\n");
    printf("Deposited Amount : INR %.2f\n", amount);
    printf("New Balance      : INR %.2f\n",
           accounts[index].balance);
}


/* Withdraw Money */

void withdrawMoney(int index)
{
    float amount;

    printf("\n===============================================\n");
    printf("                WITHDRAW MONEY                \n");
    printf("===============================================\n");

    printf("Enter amount to withdraw: INR ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid amount!\n");
        return;
    }

    if (amount > accounts[index].balance)
    {
        printf("\nInsufficient balance!\n");
        printf("Available Balance: INR %.2f\n",
               accounts[index].balance);
        return;
    }

    accounts[index].balance -= amount;

    saveAccounts();

    addTransaction(
        accounts[index].accountNumber,
        "WITHDRAW",
        amount,
        accounts[index].balance,
        0
    );

    printf("\nWithdrawal successful!\n");
    printf("Withdrawn Amount : INR %.2f\n", amount);
    printf("Remaining Balance: INR %.2f\n",
           accounts[index].balance);
}


/* Transfer Money */

void transferMoney(int index)
{
    int receiverNumber;
    int receiverIndex;
    float amount;

    printf("\n===============================================\n");
    printf("                 MONEY TRANSFER               \n");
    printf("===============================================\n");

    printf("Enter receiver account number: ");
    scanf("%d", &receiverNumber);

    receiverIndex = findAccount(receiverNumber);

    if (receiverIndex == -1)
    {
        printf("\nReceiver account not found!\n");
        return;
    }

    if (receiverIndex == index)
    {
        printf("\nYou cannot transfer money to yourself!\n");
        return;
    }

    printf("Receiver Name: %s\n",
           accounts[receiverIndex].name);

    printf("Enter amount to transfer: INR ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("\nInvalid amount!\n");
        return;
    }

    if (amount > accounts[index].balance)
    {
        printf("\nInsufficient balance!\n");
        return;
    }

    accounts[index].balance -= amount;

    accounts[receiverIndex].balance += amount;

    saveAccounts();

    addTransaction(
        accounts[index].accountNumber,
        "TRANSFER OUT",
        amount,
        accounts[index].balance,
        receiverNumber
    );

    addTransaction(
        accounts[receiverIndex].accountNumber,
        "TRANSFER IN",
        amount,
        accounts[receiverIndex].balance,
        accounts[index].accountNumber
    );

    printf("\n===============================================\n");
    printf("             TRANSFER SUCCESSFUL              \n");
    printf("===============================================\n");

    printf("Transferred To : %s\n",
           accounts[receiverIndex].name);

    printf("Amount         : INR %.2f\n", amount);

    printf("Your Balance   : INR %.2f\n",
           accounts[index].balance);

    printf("===============================================\n");
}


/* Transaction History */

void showTransactions(int index)
{
    int i;
    int found = 0;

    printf("\n");
    printf("====================================================================\n");
    printf("                     TRANSACTION HISTORY                           \n");
    printf("====================================================================\n");

    printf("%-20s %-18s %-12s %-12s\n",
           "DATE & TIME",
           "TYPE",
           "AMOUNT",
           "BALANCE");

    printf("--------------------------------------------------------------------\n");

    for (i = 0; i < transactionCount; i++)
    {
        if (transactions[i].accountNumber ==
            accounts[index].accountNumber)
        {
            printf("%-20s %-18s INR %-8.2f INR %-8.2f\n",
                   transactions[i].dateTime,
                   transactions[i].type,
                   transactions[i].amount,
                   transactions[i].balanceAfter);

            found = 1;
        }
    }

    if (!found)
    {
        printf("No transactions found.\n");
    }

    printf("====================================================================\n");
}


/* Bank Statement */

void bankStatement(int index)
{
    int i;
    int found = 0;

    printf("\n");
    printf("===============================================================\n");
    printf("                       BANK STATEMENT                          \n");
    printf("===============================================================\n");

    printf("Account Number : %d\n",
           accounts[index].accountNumber);

    printf("Account Holder : %s\n",
           accounts[index].name);

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < transactionCount; i++)
    {
        if (transactions[i].accountNumber ==
            accounts[index].accountNumber)
        {
            printf("\nDate       : %s",
                   transactions[i].dateTime);

            printf("\nTransaction: %s",
                   transactions[i].type);

            printf("\nAmount     : INR %.2f",
                   transactions[i].amount);

            if (transactions[i].otherAccount != 0)
            {
                printf("\nOther A/C  : %d",
                       transactions[i].otherAccount);
            }

            printf("\nBalance    : INR %.2f\n",
                   transactions[i].balanceAfter);

            printf("-----------------------------------------------\n");

            found = 1;
        }
    }

    if (!found)
    {
        printf("\nNo transaction available.\n");
    }

    printf("\nCurrent Balance: INR %.2f\n",
           accounts[index].balance);

    printf("===============================================================\n");
}


/* Account Summary */

void accountSummary(int index)
{
    int i;
    int deposits = 0;
    int withdrawals = 0;
    int transfersOut = 0;
    int transfersIn = 0;

    float totalDeposits = 0;
    float totalWithdrawals = 0;
    float totalTransfersOut = 0;
    float totalTransfersIn = 0;

    for (i = 0; i < transactionCount; i++)
    {
        if (transactions[i].accountNumber ==
            accounts[index].accountNumber)
        {
            if (strcmp(transactions[i].type,
                       "DEPOSIT") == 0)
            {
                deposits++;
                totalDeposits +=
                    transactions[i].amount;
            }

            else if (strcmp(transactions[i].type,
                            "WITHDRAW") == 0)
            {
                withdrawals++;
                totalWithdrawals +=
                    transactions[i].amount;
            }

            else if (strcmp(transactions[i].type,
                            "TRANSFER OUT") == 0)
            {
                transfersOut++;
                totalTransfersOut +=
                    transactions[i].amount;
            }

            else if (strcmp(transactions[i].type,
                            "TRANSFER IN") == 0)
            {
                transfersIn++;
                totalTransfersIn +=
                    transactions[i].amount;
            }
        }
    }

    printf("\n===============================================\n");
    printf("                 ACCOUNT SUMMARY              \n");
    printf("===============================================\n");

    printf("Account Number       : %d\n",
           accounts[index].accountNumber);

    printf("Account Holder       : %s\n",
           accounts[index].name);

    printf("Current Balance      : INR %.2f\n",
           accounts[index].balance);

    printf("-----------------------------------------------\n");

    printf("Total Deposits       : INR %.2f\n",
           totalDeposits);

    printf("Total Withdrawals    : INR %.2f\n",
           totalWithdrawals);

    printf("Transfer Out         : INR %.2f\n",
           totalTransfersOut);

    printf("Transfer In          : INR %.2f\n",
           totalTransfersIn);

    printf("-----------------------------------------------\n");

    printf("Deposit Transactions : %d\n",
           deposits);

    printf("Withdrawal Trans.    : %d\n",
           withdrawals);

    printf("Transfer Out Trans.  : %d\n",
           transfersOut);

    printf("Transfer In Trans.   : %d\n",
           transfersIn);

    printf("===============================================\n");
}


/* Display Profile */

void displayProfile(int index)
{
    printf("\n===============================================\n");
    printf("                 ACCOUNT PROFILE              \n");
    printf("===============================================\n");

    printf("Account Number : %d\n",
           accounts[index].accountNumber);

    printf("Name           : %s\n",
           accounts[index].name);

    printf("Phone          : %s\n",
           accounts[index].phone);

    printf("Email          : %s\n",
           accounts[index].email);

    printf("Balance        : INR %.2f\n",
           accounts[index].balance);

    printf("===============================================\n");
}


/* Change PIN */

void changePin(int index)
{
    int oldPin;
    int newPin;
    int confirmPin;

    printf("\n===============================================\n");
    printf("                  CHANGE PIN                  \n");
    printf("===============================================\n");

    printf("Enter current PIN: ");
    scanf("%d", &oldPin);

    if (oldPin != accounts[index].pin)
    {
        printf("\nIncorrect current PIN!\n");
        return;
    }

    printf("Enter new 4-digit PIN: ");
    scanf("%d", &newPin);

    if (newPin < 1000 || newPin > 9999)
    {
        printf("\nPIN must contain 4 digits.\n");
        return;
    }

    printf("Confirm new PIN: ");
    scanf("%d", &confirmPin);

    if (newPin != confirmPin)
    {
        printf("\nPIN confirmation failed!\n");
        return;
    }

    accounts[index].pin = newPin;

    saveAccounts();

    printf("\nPIN changed successfully!\n");
}


/* End of Program */