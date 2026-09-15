#include "header.h"

const char *RECORDS = "./data/records.txt";

int getAccountFromFile(FILE *ptr, char name[50], struct Record *r)
{
    return fscanf(ptr, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
    fprintf(ptr, "%d %d %s %d %d/%d/%d %s %s %.2lf %s\n\n",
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

void stayOrReturn(int notGood, void f(struct User u), struct User u)
{
    int option;
    if (notGood == 0)
    {
        system("clear");
        printf("\n✖ Record not found!!\n");
    invalid:
        printf("\nEnter 0 to try again, 1 to return to main menu and 2 to exit:");
        scanf("%d", &option);
        if (option == 0)
            f(u);
        else if (option == 1)
            mainMenu(u);
        else if (option == 2)
            exit(0);
        else
        {
            printf("Insert a valid operation!\n");
            goto invalid;
        }
    }
    else
    {
        printf("\nEnter 1 to go to the main menu and 0 to exit:");
        scanf("%d", &option);
    }
    if (option == 1)
    {
        system("clear");
        mainMenu(u);
    }
    else
    {
        system("clear");
        exit(1);
    }
}

void success(struct User u)
{
    int option;
    printf("\n✔ Success!\n\n");
invalid:
    printf("Enter 1 to go to the main menu and 0 to exit!\n");
    scanf("%d", &option);
    system("clear");
    if (option == 1)
    {
        mainMenu(u);
    }
    else if (option == 0)
    {
        exit(1);
    }
    else
    {
        printf("Insert a valid operation!\n");
        goto invalid;
    }
}
int getNextAccountId(void)
{
    FILE *file;
    struct Record r;
    int lastId = -1;

    file = fopen("./data/records.txt", "r");

    if (file == NULL)
    {
        return (0);
    }

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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

    return (lastId + 1);
}

void createNewAcc(struct User u)
{
    struct Record r;
    struct Record cr;
    char userName[50];
    FILE *pf = fopen(RECORDS, "a+");

    r.id = getNextAccountId();

        r.id = 0;

    while (getAccountFromFile(pf, userName, &cr))
    {
        if (cr.id >= r.id)
        {
            r.id = cr.id + 1;
        }
    }

    rewind(pf);

noAccount:
    system("clear");
    printf("\t\t\t===== New record =====\n");

while (1)
{

    printf("\nEnter today's date(dd/mm/yyyy):");
    scanf("%d/%d/%d", &r.deposit.day, &r.deposit.month, &r.deposit.year);

    if (r.deposit.month >= 1 && r.deposit.month <= 12 &&
        r.deposit.day >= 1 && r.deposit.day <= 31)
    {
        break;
    }

    printf("\nInvalid date! Please try again.\n");
    }

    printf("\nEnter the account number:");
    scanf("%d", &r.accountNbr);

    while (getAccountFromFile(pf, userName, &cr))
    {
        if (strcmp(userName, u.name) == 0 && cr.accountNbr == r.accountNbr)
        {
            printf("✖ This Account already exists for this user\n\n");
            goto noAccount;
        }
    }
    printf("\nEnter the country:");
    scanf("%99s", r.country);
    printf("\nEnter the phone number:");
    scanf("%19s", r.phone);
    printf("\nEnter amount to deposit: $");
    scanf("%lf", &r.amount);
    printf("\nChoose the type of account:\n\t-> saving\n\t-> current\n\t-> fixed01(for 1 year)\n\t-> fixed02(for 2 years)\n\t-> fixed03(for 3 years)\n\n\tEnter your choice:");
    scanf("%9s", r.accountType);

    saveAccountToFile(pf, u, r);

    fclose(pf);
    success(u);

    

}

void checkAllAccounts(struct User u)
{
    char userName[100];
    struct Record r;

    FILE *pf = fopen(RECORDS, "r");
    

    system("clear");
    printf("\t\t====== All accounts from user, %s =====\n\n", u.name);
    while (getAccountFromFile(pf, userName, &r))
    {
        if (strcmp(userName, u.name) == 0)
        {
            printf("_____________________\n");
            printf("\nAccount number:%d\nDeposit Date:%d/%d/%d \ncountry:%s \nPhone number:%s \nAmount deposited: $%.2f \nType Of Account:%s\n",
                   r.accountNbr,
                   r.deposit.day,
                   r.deposit.month,
                   r.deposit.year,
                   r.country,
                   r.phone,
                   r.amount,
                   r.accountType);
        }
    }
    fclose(pf);
    success(u);
}

void updateAccount(struct User u)
{
    FILE *file;
    FILE *temp;
    struct Record r;
    int accountNbr;
    int found = 0;
    int option;

    file = fopen("./data/records.txt", "r");

    if (file == NULL)
    {
        printf("Error! opening file\n");
        return;
    }

    temp = fopen("./data/temp.txt", "w");

    if (temp == NULL)
    {
        printf("Error! opening temporary file\n");
        fclose(file);
        return;
    }

    system("clear");

    printf("\n\t\t===== UPDATE ACCOUNT =====\n\n");
    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
        if (r.accountNbr == accountNbr && r.userId == u.id)
        {
            found = 1;

            printf("\nWhat do you want to update?\n");
            printf("[1] Country\n");
            printf("[2] Phone\n");
            printf("[3] Account type\n");
            printf("[4] Amount\n");
            printf("Choice: ");
            scanf("%d", &option);

            switch (option)
            {
            case 1:
                printf("Enter new country: ");
                scanf("%99s", r.country);
                break;

            case 2:
                printf("Enter new phone: ");
                scanf("%19s", r.phone);
                break;

            case 3:
                printf("Enter new account type: ");
                scanf("%9s", r.accountType);
                break;

            case 4:
                printf("Enter new amount: ");
                scanf("%lf", &r.amount);
                break;

            default:
                printf("Invalid option!\n");
                fclose(file);
                fclose(temp);
                remove("./data/temp.txt");
                return;
            }
        }

        fprintf(temp, "%d %d %s %d %d/%d/%d %s %s %.2lf %s\n\n",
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
        printf("\nAccount not found or does not belong to you.\n");
        remove("./data/temp.txt");
        return;
    }

    remove("./data/records.txt");
    rename("./data/temp.txt", "./data/records.txt");

    printf("\nAccount updated successfully!\n");
}

void checkAccount(struct User u)
{
    FILE *file;
    struct Record r;
    int accountNbr;
    int found = 0;

    file = fopen("./data/records.txt", "r");

    if (file == NULL)
    {
        printf("Error! opening file\n");
        return;
    }

    system("clear");

    printf("\n\t\t===== CHECK ACCOUNT =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
        if (r.accountNbr == accountNbr && r.userId == u.id)
        {
            printf("\nAccount ID      : %d\n", r.id);
            printf("Account Number  : %d\n", r.accountNbr);
            printf("Owner           : %s\n", r.name);
            printf("Country         : %s\n", r.country);
            printf("Phone           : %s\n", r.phone);
            printf("Amount          : %.2f $\n", r.amount);
            printf("Account Type    : %s\n", r.accountType);
            printf("Deposit Date    : %d/%d/%d\n",
                   r.deposit.month,
                   r.deposit.day,
                   r.deposit.year);

            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("\nAccount not found or does not belong to you.\n");
    }

    fclose(file);
}

void makeTransaction(struct User u)
{
    FILE *file;
    FILE *temp;
    struct Record r;
    int accountNbr;
    int targetAccountNbr;
    int found = 0;
    int targetFound = 0;
    int choice;
    double amount;

    printf("\n\t\t===== MAKE TRANSACTION =====\n\n");
    printf("[1] Deposit\n");
    printf("[2] Withdraw\n");
    printf("[3] Transfer\n");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    if (choice != 1 && choice != 2 && choice != 3)
    {
        printf("\nInvalid choice!\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &accountNbr);

    if (choice == 3)
    {
        printf("Enter target account number: ");
        scanf("%d", &targetAccountNbr);

        if (accountNbr == targetAccountNbr)
        {
            printf("\nYou cannot transfer money to the same account.\n");
            return;
        }
    }

    /*
     * Pour un transfert :
     * on vérifie d'abord que le compte destinataire existe.
     */
    if (choice == 3)
    {
        file = fopen("./data/records.txt", "r");

        if (file == NULL)
        {
            printf("Error! opening file\n");
            return;
        }

        while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
            if (r.accountNbr == targetAccountNbr)
            {
                targetFound = 1;
                break;
            }
        }

        fclose(file);

        if (!targetFound)
        {
            printf("\nTarget account not found.\n");
            return;
        }
    }

    /*
     * Première lecture :
     * on cherche le compte de l'utilisateur.
     */
    file = fopen("./data/records.txt", "r");

    if (file == NULL)
    {
        printf("Error! opening file\n");
        return;
    }

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
        if (r.accountNbr == accountNbr && r.userId == u.id)
        {
            found = 1;

            printf("\nCurrent balance: %.2f $\n", r.amount);

            if (choice == 1)
            {
                printf("Enter amount to deposit: ");
                scanf("%lf", &amount);

                if (amount <= 0)
                {
                    printf("\nInvalid amount!\n");
                    fclose(file);
                    return;
                }

                break;
            }

            if (choice == 2)
            {
                printf("Enter amount to withdraw: ");
                scanf("%lf", &amount);

                if (amount <= 0)
                {
                    printf("\nInvalid amount!\n");
                    fclose(file);
                    return;
                }

                if (amount > r.amount)
                {
                    printf("\nInsufficient balance!\n");
                    fclose(file);
                    return;
                }

                break;
            }

            if (choice == 3)
            {
                printf("Enter amount to transfer: ");
                scanf("%lf", &amount);

                if (amount <= 0)
                {
                    printf("\nInvalid amount!\n");
                    fclose(file);
                    return;
                }

                if (amount > r.amount)
                {
                    printf("\nInsufficient balance!\n");
                    fclose(file);
                    return;
                }

                break;
            }
        }
    }

    fclose(file);

    if (!found)
    {
        printf("\nAccount not found or does not belong to you.\n");
        return;
    }

    /*
     * Deuxième lecture :
     * on modifie le ou les comptes
     * et on écrit le résultat dans temp.txt.
     */
    file = fopen("./data/records.txt", "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error! opening file\n");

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

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
        if (choice == 1)
        {
            if (r.accountNbr == accountNbr && r.userId == u.id)
            {
                r.amount += amount;

                printf("\nDeposit successful!\n");
                printf("New balance: %.2f $\n", r.amount);
            }
        }

        if (choice == 2)
        {
            if (r.accountNbr == accountNbr && r.userId == u.id)
            {
                r.amount -= amount;

                printf("\nWithdrawal successful!\n");
                printf("New balance: %.2f $\n", r.amount);
            }
        }

        if (choice == 3)
        {
            if (r.accountNbr == accountNbr && r.userId == u.id)
            {
                r.amount -= amount;
            }
            else if (r.accountNbr == targetAccountNbr)
            {
                r.amount += amount;
            }
        }

        fprintf(temp,"%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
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

    remove("./data/records.txt");
    rename("./data/temp.txt", "./data/records.txt");

    if (choice == 3)
    {
        printf("\nTransfer successful!\n");
        printf("Amount transferred: %.2f $\n", amount);
    }
}

void removeAccount(struct User u)
{
    FILE *file;
    FILE *temp;
    struct Record r;
    int accountNbr;
    int found = 0;

    printf("\n\t\t===== REMOVE ACCOUNT =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    file = fopen("./data/records.txt", "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error! opening file\n");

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

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
        if (r.accountNbr == accountNbr && r.userId == u.id)
        {
            found = 1;
            continue;
        }

        fprintf(temp,"%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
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
        printf("\nAccount not found or does not belong to you.\n");
        return;
    }

    remove("./data/records.txt");
    rename("./data/temp.txt", "./data/records.txt");

    printf("\nAccount removed successfully!\n");
}

void transferOwnership(struct User u)
{
    FILE *file;
    FILE *temp;
    FILE *users;
    struct Record r;
    struct User newUser;
    int accountNbr;
    int newUserId;
    int found = 0;
    int userFound = 0;

    printf("\n\t\t===== TRANSFER OWNERSHIP =====\n\n");

    printf("Enter account number: ");
    scanf("%d", &accountNbr);

    printf("Enter new user ID: ");
    scanf("%d", &newUserId);

    if (newUserId == u.id)
{
    printf("\nYou already own this account.\n");
    return;
}

    users = fopen("./data/users.txt", "r");

    if (users == NULL)
    {
        printf("Error! opening users file\n");
        return;
    }

    while (fscanf(users, "%d %49s %49s",
                  &newUser.id,
                  newUser.name,
                  newUser.password) == 3)
    {
        if (newUser.id == newUserId)
        {
            userFound = 1;
            break;
        }
    }

    fclose(users);

    if (!userFound)
    {
        printf("\nUser not found.\n");
        return;
    }

    file = fopen("./data/records.txt", "r");
    temp = fopen("./data/temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("Error! opening file\n");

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

    while (fscanf(file, "%d %d %99s %d %d/%d/%d %99s %19s %lf %9s",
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
        if (r.accountNbr == accountNbr && r.userId == u.id)
        {
            r.userId = newUserId;
            strcpy(r.name, newUser.name);
            found = 1;
        }

        fprintf(temp,"%d %d %s %d %d/%d/%d %s %s %.2f %s\n",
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
        printf("\nAccount not found or does not belong to you.\n");
        return;
    }

    remove("./data/records.txt");
    rename("./data/temp.txt", "./data/records.txt");

    printf("\nOwnership transferred successfully!\n");
}
