#include "header.h"

const char *RECORDS = "./data/records.txt";

int getAccountFromFile(FILE *ptr, char name[50], struct Record *r)
{
    return fscanf(ptr,
                  "%d %d %49s %d %d/%d/%d %99s %19s %lf %9s",
                  &r->id,
                  &r->userId,
                  name,
                  &r->accountNbr,
                  &r->deposit.month,
                  &r->deposit.day,
                  &r->deposit.year,
                  r->country,
                  r->phone,
                  &r->amount,
                  r->accountType) == 11;
}

void saveAccountToFile(FILE *ptr, struct User u, struct Record r)
{
    fprintf(ptr,
            "%d %d %s %d %d/%d/%d %s %s %.2lf %s\n",
            r.id,
            u.id,
            u.name,
            r.accountNbr,
            r.deposit.month,
            r.deposit.day,
            r.deposit.year,
            r.country,
            r.phone,
            r.amount,
            r.accountType);
}

int getNextAccountId(void)
{
    FILE *file;
    struct Record r;

    int lastId = -1;

    file = fopen(RECORDS, "r");

    if (file == NULL)
    {
        return 0;
    }

    while (fscanf(file,
                  "%d %d %49s %d %d/%d/%d %99s %19s %lf %9s",
                  &r.id,
                  &r.userId,
                  r.name,
                  &r.accountNbr,
                  &r.deposit.month,
                  &r.deposit.day,
                  &r.deposit.year,
                  r.country,
                  r.phone,
                  &r.amount,
                  r.accountType) == 11)
    {
        if (r.id > lastId)
        {
            lastId = r.id;
        }
    }

    fclose(file);

    return lastId + 1;
}

/*
 * Affiche les intérêts demandés par le sujet.
 */
void displayInterest(struct Record r)
{
    if (strcmp(r.accountType, "saving") == 0)
    {
        printf("\n");
        printf("Interest:\n");
        printf("Gain on the 10th of every month: $5.84\n");
    }
    else if (strcmp(r.accountType, "fixed01") == 0)
    {
        printf("\n");
        printf("Interest:\n");
        printf("Gain on %d/%d/%d: $40.05\n",
               r.deposit.day,
               r.deposit.month,
               r.deposit.year + 1);
    }
    else if (strcmp(r.accountType, "fixed02") == 0)
    {
        printf("\n");
        printf("Interest:\n");
        printf("Gain on %d/%d/%d: $100.12\n",
               r.deposit.day,
               r.deposit.month,
               r.deposit.year + 2);
    }
    else if (strcmp(r.accountType, "fixed03") == 0)
    {
        printf("\n");
        printf("Interest:\n");
        printf("Gain on %d/%d/%d: $240.29\n",
               r.deposit.day,
               r.deposit.month,
               r.deposit.year + 3);
    }
}

void createNewAcc(struct User u)
{
    FILE *file;
    struct Record r;
    struct Record existing;
    char name[50];

    file = fopen(RECORDS, "a+");

    if (file == NULL)
    {
        printf("Error opening records file.\n");
        return;
    }

    r.id = getNextAccountId();

    system("clear");

    printf("\n");
    printf("\t\t\t===== NEW ACCOUNT =====\n\n");

    printf("Enter today's date(dd/mm/yyyy): ");
    scanf("%d/%d/%d",
          &r.deposit.day,
          &r.deposit.month,
          &r.deposit.year);

    if (r.deposit.month < 1 ||
        r.deposit.month > 12 ||
        r.deposit.day < 1 ||
        r.deposit.day > 31)
    {
        printf("\n✖ Invalid date!\n");
        fclose(file);
        return;
    }

    printf("Enter the account number: ");
    scanf("%d", &r.accountNbr);

    /*
     * Le numéro de compte doit être unique
     * pour cet utilisateur.
     */
    rewind(file);

    while (getAccountFromFile(file, name, &existing))
    {
        if (existing.accountNbr == r.accountNbr &&
            existing.userId == u.id)
        {
            printf("\n");
            printf("✖ This account already exists for this user.\n");

            fclose(file);
            return;
        }
    }

    printf("Enter the country: ");
    scanf("%99s", r.country);

    printf("Enter the phone number: ");
    scanf("%19s", r.phone);

    printf("Enter amount to deposit: $");
    scanf("%lf", &r.amount);

    if (r.amount < 0)
    {
        printf("\n✖ Invalid amount.\n");
        fclose(file);
        return;
    }

    printf("\n");
    printf("Choose the type of account:\n");
    printf("\t-> saving\n");
    printf("\t-> current\n");
    printf("\t-> fixed01(for 1 year)\n");
    printf("\t-> fixed02(for 2 years)\n");
    printf("\t-> fixed03(for 3 years)\n");
    printf("\nEnter your choice: ");

    scanf("%9s", r.accountType);

    if (strcmp(r.accountType, "saving") != 0 &&
        strcmp(r.accountType, "current") != 0 &&
        strcmp(r.accountType, "fixed01") != 0 &&
        strcmp(r.accountType, "fixed02") != 0 &&
        strcmp(r.accountType, "fixed03") != 0)
    {
        printf("\n✖ Invalid account type.\n");
        fclose(file);
        return;
    }

    saveAccountToFile(file, u, r);

    fclose(file);

    printf("\n");
    printf("✔ Account created successfully!\n");
}

void checkAllAccounts(struct User u)
{
    FILE *file;
    struct Record r;
    char name[50];
    int found = 0;

    file = fopen(RECORDS, "r");

    if (file == NULL)
    {
        printf("Error opening records file.\n");
        return;
    }

    system("clear");

    printf("\n");
    printf("\t\t\t===== ALL ACCOUNTS =====\n\n");

    while (getAccountFromFile(file, name, &r))
    {
        if (r.userId == u.id)
        {
            found = 1;

            printf("----------------------------------------\n");
            printf("Account number : %d\n", r.accountNbr);
            printf("Owner          : %s\n", r.name);
            printf("Country        : %s\n", r.country);
            printf("Phone          : %s\n", r.phone);
            printf("Amount         : $%.2f\n", r.amount);
            printf("Type           : %s\n", r.accountType);
            printf("Deposit date   : %d/%d/%d\n",
                   r.deposit.day,
                   r.deposit.month,
                   r.deposit.year);

            displayInterest(r);
            printf("----------------------------------------\n\n");
        }
    }

    fclose(file);

    if (!found)
    {
        printf("No account found for %s.\n", u.name);
    }
}

void checkAccount(struct User u)
{
    FILE *file;
    struct Record r;
    char name[50];

    int accountNbr;
    int found = 0;

    file = fopen(RECORDS, "r");

    if (file == NULL)
    {
        printf("Error opening records file.\n");
        return;
    }

    system("clear");

    printf("\n");
    printf("\t\t\t===== CHECK ACCOUNT =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    while (getAccountFromFile(file, name, &r))
    {
        if (r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            found = 1;

            printf("\n");
            printf("Account ID      : %d\n", r.id);
            printf("Account Number  : %d\n", r.accountNbr);
            printf("Owner           : %s\n", r.name);
            printf("Country         : %s\n", r.country);
            printf("Phone           : %s\n", r.phone);
            printf("Amount          : $%.2f\n", r.amount);
            printf("Account Type    : %s\n", r.accountType);
            printf("Deposit Date    : %d/%d/%d\n",
                   r.deposit.day,
                   r.deposit.month,
                   r.deposit.year);

            displayInterest(r);

            break;
        }
    }

    fclose(file);

    if (!found)
    {
        printf("\n");
        printf("✖ Account does not exist or does not belong to you.\n");
    }
}

void updateAccount(struct User u)
{
    FILE *file;
    FILE *temp;

    struct Record r;

    int accountNbr;
    int option;
    int found = 0;

    file = fopen(RECORDS, "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening records file.\n");

        if (file != NULL)
        {
            fclose(file);
        }

        if (temp != NULL)
        {
            fclose(temp);
        }

        return;
    }

    system("clear");

    printf("\n");
    printf("\t\t\t===== UPDATE ACCOUNT =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    while (fscanf(file,
                  "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
                  &r.id,
                  &r.userId,
                  r.name,
                  &r.accountNbr,
                  &r.deposit.month,
                  &r.deposit.day,
                  &r.deposit.year,
                  r.country,
                  r.phone,
                  &r.amount,
                  r.accountType) == 11)
    {
        if (r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            found = 1;

            printf("\nWhat do you want to update?\n");
            printf("[1] Phone number\n");
            printf("[2] Country\n");
            printf("Choice: ");

            scanf("%d", &option);

            if (option == 1)
            {
                printf("Enter new phone number: ");
                scanf("%19s", r.phone);
            }
            else if (option == 2)
            {
                printf("Enter new country: ");
                scanf("%99s", r.country);
            }
            else
            {
                printf("\n✖ Invalid option.\n");
            }
        }

        fprintf(temp,
                "%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
                r.id,
                r.userId,
                r.name,
                r.accountNbr,
                r.deposit.month,
                r.deposit.day,
                r.deposit.year,
                r.country,
                r.phone,
                r.amount,
                r.accountType);
    }

    fclose(file);
    fclose(temp);

    if (!found)
    {
        remove("./data/temp.txt");

        printf("\n");
        printf("✖ Account does not exist or does not belong to you.\n");

        return;
    }

    remove(RECORDS);
    rename("./data/temp.txt", RECORDS);

    printf("\n");
    printf("✔ Account updated successfully!\n");
}

void makeTransaction(struct User u)
{
    FILE *file;
    FILE *temp;

    struct Record r;

    int accountNbr;
    int targetAccountNbr;
    int choice;

    int found = 0;
    int targetFound = 0;

    double amount;

    system("clear");

    printf("\n");
    printf("\t\t\t===== MAKE TRANSACTION =====\n\n");

    printf("[1] Deposit\n");
    printf("[2] Withdraw\n");
    printf("[3] Transfer\n");

    printf("\nChoice: ");
    scanf("%d", &choice);

    if (choice < 1 || choice > 3)
    {
        printf("\n✖ Invalid choice.\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &accountNbr);

    /*
     * Vérification du compte de départ.
     */
    file = fopen(RECORDS, "r");

    if (file == NULL)
    {
        printf("Error opening records file.\n");
        return;
    }

    while (getAccountFromFile(file, r.name, &r))
    {
        if (r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            found = 1;

            /*
             * Les comptes fixed ne peuvent pas
             * effectuer de dépôt/retrait.
             */
            if (strcmp(r.accountType, "fixed01") == 0 ||
                strcmp(r.accountType, "fixed02") == 0 ||
                strcmp(r.accountType, "fixed03") == 0)
            {
                printf("\n");
                printf("✖ It is not possible to withdraw or deposit ");
                printf("for fixed accounts.\n");

                fclose(file);
                return;
            }

            break;
        }
    }

    fclose(file);

    if (!found)
    {
        printf("\n");
        printf("✖ Account does not exist or does not belong to you.\n");

        return;
    }

    if (choice == 3)
    {
        printf("Enter target account number: ");
        scanf("%d", &targetAccountNbr);

        if (targetAccountNbr == accountNbr)
        {
            printf("\n✖ You cannot transfer to the same account.\n");
            return;
        }

        file = fopen(RECORDS, "r");

        if (file == NULL)
        {
            printf("Error opening records file.\n");
            return;
        }

        while (getAccountFromFile(file, r.name, &r))
        {
            if (r.accountNbr == targetAccountNbr)
            {
                targetFound = 1;
                break;
            }
        }

        fclose(file);

        if (!targetFound)
        {
            printf("\n✖ Target account does not exist.\n");
            return;
        }
    }

    printf("\nEnter amount: $");
    scanf("%lf", &amount);

    if (amount <= 0)
    {
        printf("\n✖ Invalid amount.\n");
        return;
    }

    /*
     * Vérification du solde pour retrait/transfer.
     */
    if (choice == 2 || choice == 3)
    {
        file = fopen(RECORDS, "r");

        if (file == NULL)
        {
            printf("Error opening records file.\n");
            return;
        }

        while (getAccountFromFile(file, r.name, &r))
        {
            if (r.accountNbr == accountNbr &&
                r.userId == u.id)
            {
                if (amount > r.amount)
                {
                    printf("\n");
                    printf("✖ Insufficient balance!\n");
                    printf("Available balance: $%.2f\n", r.amount);

                    fclose(file);
                    return;
                }

                break;
            }
        }

        fclose(file);
    }

    file = fopen(RECORDS, "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening records file.\n");

        if (file != NULL)
        {
            fclose(file);
        }

        if (temp != NULL)
        {
            fclose(temp);
        }

        return;
    }

    while (getAccountFromFile(file, r.name, &r))
    {
        /*
         * DEPOT
         */
        if (choice == 1 &&
            r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            r.amount += amount;
        }

        /*
         * RETRAIT
         */
        if (choice == 2 &&
            r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            r.amount -= amount;
        }

        /*
         * TRANSFERT
         */
        if (choice == 3)
        {
            if (r.accountNbr == accountNbr &&
                r.userId == u.id)
            {
                r.amount -= amount;
            }
            else if (r.accountNbr == targetAccountNbr)
            {
                r.amount += amount;
            }
        }

        fprintf(temp,
                "%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
                r.id,
                r.userId,
                r.name,
                r.accountNbr,
                r.deposit.month,
                r.deposit.day,
                r.deposit.year,
                r.country,
                r.phone,
                r.amount,
                r.accountType);
    }

    fclose(file);
    fclose(temp);

    remove(RECORDS);
    rename("./data/temp.txt", RECORDS);

    if (choice == 1)
    {
        printf("\n");
        printf("✔ Deposit successful!\n");
    }
    else if (choice == 2)
    {
        printf("\n");
        printf("✔ Withdrawal successful!\n");
    }
    else
    {
        printf("\n");
        printf("✔ Transfer successful!\n");
    }
}

void removeAccount(struct User u)
{
    FILE *file;
    FILE *temp;

    struct Record r;

    int accountNbr;
    int found = 0;

    system("clear");

    printf("\n");
    printf("\t\t\t===== REMOVE ACCOUNT =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    file = fopen(RECORDS, "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening records file.\n");

        if (file != NULL)
        {
            fclose(file);
        }

        if (temp != NULL)
        {
            fclose(temp);
        }

        return;
    }

    while (getAccountFromFile(file, r.name, &r))
    {
        if (r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            found = 1;
            continue;
        }

        fprintf(temp,
                "%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
                r.id,
                r.userId,
                r.name,
                r.accountNbr,
                r.deposit.month,
                r.deposit.day,
                r.deposit.year,
                r.country,
                r.phone,
                r.amount,
                r.accountType);
    }

    fclose(file);
    fclose(temp);

    if (!found)
    {
        remove("./data/temp.txt");

        printf("\n");
        printf("✖ Account does not exist or does not belong to you.\n");

        return;
    }

    remove(RECORDS);
    rename("./data/temp.txt", RECORDS);

    printf("\n");
    printf("✔ Account removed successfully!\n");
}

void transferOwnership(struct User u)
{
    FILE *file;
    FILE *temp;
    FILE *users;

    struct Record r;
    struct User target;

    char targetName[50];

    int accountNbr;
    int found = 0;
    int userFound = 0;

    system("clear");

    printf("\n");
    printf("\t\t\t===== TRANSFER OWNERSHIP =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    /*
     * Vérifie que le compte appartient
     * bien à l'utilisateur connecté.
     */
    file = fopen(RECORDS, "r");

    if (file == NULL)
    {
        printf("Error opening records file.\n");
        return;
    }

    while (getAccountFromFile(file, r.name, &r))
    {
        if (r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found)
    {
        printf("\n");
        printf("✖ Account does not exist or does not belong to you.\n");
        return;
    }

    printf("Enter new owner username: ");
    scanf("%49s", targetName);

    if (strcmp(targetName, u.name) == 0)
    {
        printf("\n");
        printf("✖ You already own this account.\n");
        return;
    }

    /*
     * Recherche de Laura, ou du nouvel utilisateur.
     */
    users = fopen("./data/users.txt", "r");

    if (users == NULL)
    {
        printf("Error opening users file.\n");
        return;
    }

    while (fscanf(users,
                  "%d %49s %49s",
                  &target.id,
                  target.name,
                  target.password) == 3)
    {
        if (strcmp(target.name, targetName) == 0)
        {
            userFound = 1;
            break;
        }
    }

    fclose(users);

    if (!userFound)
    {
        printf("\n");
        printf("✖ User does not exist.\n");
        return;
    }

    /*
     * Modification de records.txt.
     */
    file = fopen(RECORDS, "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error opening records file.\n");

        if (file != NULL)
        {
            fclose(file);
        }

        if (temp != NULL)
        {
            fclose(temp);
        }

        return;
    }

    while (getAccountFromFile(file, r.name, &r))
    {
        if (r.accountNbr == accountNbr &&
            r.userId == u.id)
        {
            r.userId = target.id;
            strcpy(r.name, target.name);
        }

        fprintf(temp,
                "%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
                r.id,
                r.userId,
                r.name,
                r.accountNbr,
                r.deposit.month,
                r.deposit.day,
                r.deposit.year,
                r.country,
                r.phone,
                r.amount,
                r.accountType);
    }

    fclose(file);
    fclose(temp);

    remove(RECORDS);
    rename("./data/temp.txt", RECORDS);

    printf("\n");
    printf("✔ Ownership transferred successfully!\n");
    printf("New owner: %s\n", target.name);
}
