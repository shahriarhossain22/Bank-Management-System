#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define PASSWORD_LENGTH 8

struct Account
{
    int accountNo;
    char firstName[30];
    char lastName[30];
    char emailAddress[50];
    char accountType[10];
    char password[20];
    float balance;
};

struct Account accounts[MAX_ACCOUNTS];
int totalAccounts = 0;

void signUp();
void login();
void accountMenu(struct Account *acc);
void viewAccount(struct Account *acc);
void deposit(struct Account *acc);
void withdraw(struct Account *acc);
void updateInformation(struct Account *acc);
int findAccountByNumber(int accNo);

int main()
{
    int choice;

    while (1)
    {
        printf("\n========== BANK MANAGEMENT SYSTEM ==========\n");
        printf("1. Sign Up (Create Account)\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                signUp();
                break;

            case 2:
                login();
                break;

            case 3:
                printf("\nThank you for using our Banking System!\n");
                exit(0);

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}

void signUp()
{
    struct Account acc;
    int choice;

    if (totalAccounts >= MAX_ACCOUNTS)
    {
        printf("\nAccount limit reached!\n");
        return;
    }

    printf("\n========== CREATE NEW ACCOUNT ==========\n");

    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNo);

    if (findAccountByNumber(acc.accountNo) != -1)
    {
        printf("Account number already exists! Try again.\n");
        return;
    }

    printf("Enter First Name: ");
    scanf("%29s", acc.firstName);

    printf("Enter Last Name: ");
    scanf("%29s", acc.lastName);

    printf("Enter Email: ");
    scanf("%49s", acc.emailAddress);

    printf("Enter Account Type (savings/current): ");
    scanf("%9s", acc.accountType);

    char password[50];
    int valid = 0;

    while (!valid)
    {
        printf("Enter your password (max %d characters, must include letters and digits): ",
               PASSWORD_LENGTH);

        scanf("%49s", password);

        int len = strlen(password);
        int hasDigit = 0;
        int hasLetter = 0;

        if (len == 0 || len > PASSWORD_LENGTH)
        {
            printf("Password must be up to %d characters long.\n\n",
                   PASSWORD_LENGTH);
            continue;
        }

        valid = 1;

        for (int i = 0; i < len; i++)
        {
            if (isdigit((unsigned char)password[i]))
            {
                hasDigit = 1;
            }
            else if (isalpha((unsigned char)password[i]))
            {
                hasLetter = 1;
            }
            else
            {
                valid = 0;
                printf("Invalid character detected! Use only letters and digits.\n\n");
                break;
            }
        }

        if (valid && (!hasDigit || !hasLetter))
        {
            valid = 0;
            printf("Password must include both letters and digits.\n\n");
        }

        if (valid)
        {
            strcpy(acc.password, password);
            printf("Password set successfully!\n");
        }
    }

    acc.balance = 0.0;

    accounts[totalAccounts] = acc;
    totalAccounts++;

    printf("\nAccount created successfully!\n");

    while (1)
    {
        printf("\n========== AFTER SIGN-UP ==========\n");
        printf("1. Login\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                login();
                return;

            case 2:
                return;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

void login()
{
    int accNo;
    char pass[20];
    int index;

    if (totalAccounts == 0)
    {
        printf("\nNo accounts found! Please sign up first.\n");
        return;
    }

    printf("\n========== LOGIN ==========\n");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter Password: ");
    scanf("%19s", pass);

    index = findAccountByNumber(accNo);

    if (index != -1 && strcmp(accounts[index].password, pass) == 0)
    {
        printf("\nLogin Successful!\n");

        printf("Welcome, %s %s (%s Account)\n",
               accounts[index].firstName,
               accounts[index].lastName,
               accounts[index].accountType);

        accountMenu(&accounts[index]);
    }
    else
    {
        printf("Invalid account number or password!\n");
    }
}

void accountMenu(struct Account *acc)
{
    int choice;

    while (1)
    {
        printf("\n========== ACCOUNT MENU ==========\n");
        printf("1. View Account Information\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Update Account Information\n");
        printf("5. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                viewAccount(acc);
                break;

            case 2:
                deposit(acc);
                break;

            case 3:
                withdraw(acc);
                break;

            case 4:
                updateInformation(acc);
                break;

            case 5:
                printf("\nLogging out...\n");
                return;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

void viewAccount(struct Account *acc)
{
    printf("\n========== ACCOUNT INFORMATION ==========\n");

    printf("Account Number: %d\n", acc->accountNo);
    printf("Name: %s %s\n", acc->firstName, acc->lastName);
    printf("Email: %s\n", acc->emailAddress);
    printf("Account Type: %s\n", acc->accountType);
    printf("Current Balance: %.2f\n", acc->balance);
}

void deposit(struct Account *acc)
{
    float amount;

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount! Please enter a positive value.\n");
        return;
    }

    acc->balance += amount;

    printf("Deposit successful! New Balance: %.2f\n",
           acc->balance);
}

void withdraw(struct Account *acc)
{
    float amount;

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount! Please enter a positive value.\n");
        return;
    }

    if (amount > acc->balance)
    {
        printf("Insufficient balance!\n");
        return;
    }

    acc->balance -= amount;

    printf("Withdrawal successful! New Balance: %.2f\n",
           acc->balance);
}

void updateInformation(struct Account *acc)
{
    int choice;

    while (1)
    {
        printf("\n========== UPDATE ACCOUNT INFORMATION ==========\n");
        printf("1. Update First Name\n");
        printf("2. Update Last Name\n");
        printf("3. Update Email Address\n");
        printf("4. Update Account Type\n");
        printf("5. Update Password\n");
        printf("6. Go Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter new First Name: ");
                scanf("%29s", acc->firstName);
                printf("First Name updated successfully!\n");
                break;

            case 2:
                printf("Enter new Last Name: ");
                scanf("%29s", acc->lastName);
                printf("Last Name updated successfully!\n");
                break;

            case 3:
                printf("Enter new Email Address: ");
                scanf("%49s", acc->emailAddress);
                printf("Email updated successfully!\n");
                break;

            case 4:
                printf("Enter new Account Type (savings/current): ");
                scanf("%9s", acc->accountType);
                printf("Account Type updated successfully!\n");
                break;

            case 5:
            {
                char newPass[20];

                printf("Enter new Password: ");
                scanf("%19s", newPass);

                strcpy(acc->password, newPass);

                printf("Password updated successfully!\n");
                break;
            }

            case 6:
                return;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }
}

int findAccountByNumber(int accNo)
{
    for (int i = 0; i < totalAccounts; i++)
    {
        if (accounts[i].accountNo == accNo)
        {
            return i;
        }
    }

    return -1;
}
