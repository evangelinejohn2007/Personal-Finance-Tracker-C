
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Transaction
{
    char type[20];
    char category[50];
    char date[20];
    char description[100];
    float amount;
};

void addTransaction(char type[])
{
    struct Transaction t;
    FILE *fp;

    strcpy(t.type, type);

    printf("\nEnter amount: ");
    if (scanf("%f", &t.amount) != 1 || t.amount <= 0)
    {
        printf("Invalid amount!\n");
        while (getchar() != '\n');
        return;
    }

    getchar();

    printf("Enter category: ");
    fgets(t.category, sizeof(t.category), stdin);
    t.category[strcspn(t.category, "\n")] = '\0';

    printf("Enter date (YYYY-MM-DD): ");
    fgets(t.date, sizeof(t.date), stdin);
    t.date[strcspn(t.date, "\n")] = '\0';

    printf("Enter description: ");
    fgets(t.description, sizeof(t.description), stdin);
    t.description[strcspn(t.description, "\n")] = '\0';

    fp = fopen("transactions.txt", "a");

    if (fp == NULL)
    {
        printf("Error saving transaction!\n");
        return;
    }

    fprintf(fp, "%s|%s|%s|%.2f|%s\n",
            t.type, t.category, t.date,
            t.amount, t.description);

    fclose(fp);

    printf("\nTransaction added successfully!\n");
}

void viewBalance()
{
    struct Transaction t;
    FILE *fp;
    float income = 0, expense = 0;

    fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo transactions available.\n");
        return;
    }

    while (fscanf(fp, "%19[^|]|%49[^|]|%19[^|]|%f|%99[^\n]\n",
                  t.type, t.category, t.date,
                  &t.amount, t.description) == 5)
    {
        if (strcmp(t.type, "Income") == 0)
            income += t.amount;
        else if (strcmp(t.type, "Expense") == 0)
            expense += t.amount;
    }

    fclose(fp);

    printf("\n======= FINANCIAL SUMMARY =======\n");
    printf("Total Income  : Rs. %.2f\n", income);
    printf("Total Expense : Rs. %.2f\n", expense);
    printf("Balance       : Rs. %.2f\n", income - expense);
    printf("=================================\n");
}

void viewHistory()
{
    struct Transaction t;
    FILE *fp;
    int count = 0;

    fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("\nNo transaction history found.\n");
        return;
    }

    printf("\n======= TRANSACTION HISTORY =======\n");

    while (fscanf(fp, "%19[^|]|%49[^|]|%19[^|]|%f|%99[^\n]\n",
                  t.type, t.category, t.date,
                  &t.amount, t.description) == 5)
    {
        printf("\nType        : %s", t.type);
        printf("\nCategory    : %s", t.category);
        printf("\nDate        : %s", t.date);
        printf("\nAmount      : Rs. %.2f", t.amount);
        printf("\nDescription : %s\n", t.description);
        count++;
    }

    if (count == 0)
        printf("No records available.\n");

    fclose(fp);
    printf("===================================\n");
}

void monthlySummary()
{
    struct Transaction t;
    FILE *fp;
    char month[8];
    float income = 0, expense = 0;

    printf("\nEnter month (YYYY-MM): ");
    scanf("%7s", month);

    if (strlen(month) != 7 || month[4] != '-')
    {
        printf("Invalid month format!\n");
        return;
    }

    fp = fopen("transactions.txt", "r");

    if (fp == NULL)
    {
        printf("No transactions available.\n");
        return;
    }

    while (fscanf(fp, "%19[^|]|%49[^|]|%19[^|]|%f|%99[^\n]\n",
                  t.type, t.category, t.date,
                  &t.amount, t.description) == 5)
    {
        if (strncmp(t.date, month, 7) == 0)
        {
            if (strcmp(t.type, "Income") == 0)
                income += t.amount;
            else if (strcmp(t.type, "Expense") == 0)
                expense += t.amount;
        }
    }

    fclose(fp);

    printf("\n======= MONTHLY REPORT =======\n");
    printf("Month         : %s\n", month);
    printf("Total Income  : Rs. %.2f\n", income);
    printf("Total Expense : Rs. %.2f\n", expense);
    printf("Savings       : Rs. %.2f\n", income - expense);
    printf("==============================\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n====================================\n");
        printf("       PERSONAL FINANCE TRACKER     \n");
        printf("====================================\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. View Balance\n");
        printf("4. Transaction History\n");
        printf("5. Monthly Summary\n");
        printf("6. Exit\n");
        printf("====================================\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Please enter a valid number!\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                addTransaction("Income");
                break;

            case 2:
                addTransaction("Expense");
                break;

            case 3:
                viewBalance();
                break;

            case 4:
                viewHistory();
                break;

            case 5:
                monthlySummary();
                break;

            case 6:
                printf("\nThank you for using Personal Finance Tracker!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}

