#include "header.h"

void mainMenu(struct User u)
{
    int option;

    while (1)
    {
        system("clear");

        printf("\n\n");
        printf("\t\t\t====================================\n");
        printf("\t\t\t       BANK MANAGEMENT SYSTEM\n");
        printf("\t\t\t====================================\n");
        printf("\n");
        printf("\t\t\tWelcome %s!\n", u.name);
        printf("\n");

        printf("\t\t\t[1] Create new account\n");
        printf("\t\t\t[2] Update information of account\n");
        printf("\t\t\t[3] Check account details\n");
        printf("\t\t\t[4] Check accounts\n");
        printf("\t\t\t[5] Make transaction\n");
        printf("\t\t\t[6] Remove existing account\n");
        printf("\t\t\t[7] Transfer owner\n");
        printf("\t\t\t[8] Exit\n");

        printf("\n");
        printf("\t\t\tChoose an option: ");

        scanf("%d", &option);

        switch (option)
        {
        case 1:
            createNewAcc(u);
            break;

        case 2:
            updateAccount(u);
            break;

        case 3:
            checkAccount(u);
            break;

        case 4:
            checkAllAccounts(u);
            break;

        case 5:
            makeTransaction(u);
            break;

        case 6:
            removeAccount(u);
            break;

        case 7:
            transferOwnership(u);
            break;

        case 8:
            printf("\nGoodbye!\n");
            exit(0);

        default:
            printf("\nInvalid operation!\n");
            break;
        }

        printf("\nPress ENTER to continue...");
        getchar();
        getchar();
    }
}

void initMenu(struct User *u)
{
    int option;

    while (1)
    {
        system("clear");

        printf("\n\n");
        printf("\t\t\t====================================\n");
        printf("\t\t\t       BANK MANAGEMENT SYSTEM\n");
        printf("\t\t\t====================================\n");
        printf("\n");

        printf("\t\t\t[1] Login\n");
        printf("\t\t\t[2] Register\n");
        printf("\t\t\t[3] Exit\n");

        printf("\n");
        printf("\t\t\tChoose an option: ");

        scanf("%d", &option);

        switch (option)
        {
        case 1:
        {
            const char *correctPassword;

            loginMenu(u->name, u->password);

            correctPassword = getPassword(u);

            if (strcmp(u->password, correctPassword) == 0)
            {
                printf("\n");
                printf("✔ Password Match!\n");

                return;
            }

            printf("\n");
            printf("✖ Wrong password or username!\n");

            break;
        }

        case 2:
            registerMenu(u->name, u->password);
            break;

        case 3:
            exit(0);

        default:
            printf("\nInsert a valid operation!\n");
        }

        printf("\nPress ENTER to continue...");
        getchar();
        getchar();
    }
}

int main(void)
{
    struct User u;

    initMenu(&u);
    mainMenu(u);

    return 0;
}
