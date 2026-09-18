#include <termios.h>
#include "header.h"

const char *USERS = "./data/users.txt";

void loginMenu(char a[50], char pass[50])
{
    struct termios oflags;
    struct termios nflags;

    system("clear");

    printf("\n\n");
    printf("\t\t\t====================================\n");
    printf("\t\t\t       BANK MANAGEMENT SYSTEM\n");
    printf("\t\t\t====================================\n");
    printf("\n");
    printf("\t\t\tUsername: ");

    scanf("%49s", a);

    tcgetattr(fileno(stdin), &oflags);

    nflags = oflags;
    nflags.c_lflag &= ~ECHO;
    nflags.c_lflag |= ECHONL;

    if (tcsetattr(fileno(stdin), TCSANOW, &nflags) != 0)
    {
        perror("tcsetattr");
        exit(1);
    }

    printf("\t\t\tPassword: ");
    scanf("%49s", pass);

    if (tcsetattr(fileno(stdin), TCSANOW, &oflags) != 0)
    {
        perror("tcsetattr");
        exit(1);
    }
}

const char *getPassword(struct User *u)
{
    FILE *fp;
    struct User userChecker;
    static char password[50];

    fp = fopen(USERS, "r");

    if (fp == NULL)
    {
        printf("Error! opening users file.\n");
        exit(1);
    }

    while (fscanf(fp, "%d %49s %49s",
                  &userChecker.id,
                  userChecker.name,
                  userChecker.password) == 3)
    {
        if (strcmp(userChecker.name, u->name) == 0)
        {
            u->id = userChecker.id;

            strcpy(password, userChecker.password);

            fclose(fp);

            return password;
        }
    }

    fclose(fp);

    return "no user found";
}

void registerMenu(char a[50], char pass[50])
{
    FILE *fp;
    struct User user;
    char passwordConfirm[50];

    int lastId = -1;
    int id;
    char name[50];
    char password[50];

    system("clear");

    printf("\n\n");
    printf("\t\t\t====================================\n");
    printf("\t\t\t       BANK MANAGEMENT SYSTEM\n");
    printf("\t\t\t====================================\n");
    printf("\n");
    printf("\t\t\t           REGISTER\n");
    printf("\n");

    printf("\t\t\tUsername: ");
    scanf("%49s", a);

    /*
     * Vérifie si le nom existe déjà.
     */
    fp = fopen(USERS, "r");

    if (fp == NULL)
    {
        printf("Error! opening users file.\n");
        return;
    }

    while (fscanf(fp, "%d %49s %49s",
                  &id,
                  name,
                  password) == 3)
    {
        if (id > lastId)
        {
            lastId = id;
        }

        if (strcmp(name, a) == 0)
        {
            printf("\n");
            printf("✖ This user already exists!\n");
            printf("Username \"%s\" is already registered.\n", a);

            fclose(fp);
            return;
        }
    }

    fclose(fp);

    printf("\t\t\tPassword: ");
    scanf("%49s", pass);

    printf("\t\t\tConfirm password: ");
    scanf("%49s", passwordConfirm);

    if (strcmp(pass, passwordConfirm) != 0)
    {
        printf("\n");
        printf("✖ Passwords do not match!\n");
        return;
    }

    /*
     * Nouvel ID unique.
     */
    user.id = lastId + 1;

    strcpy(user.name, a);
    strcpy(user.password, pass);

    fp = fopen(USERS, "a");

    if (fp == NULL)
    {
        printf("Error! opening users file.\n");
        return;
    }

    fprintf(fp, "%d %s %s\n",
            user.id,
            user.name,
            user.password);

    fclose(fp);

    printf("\n");
    printf("✔ User \"%s\" registered successfully!\n", user.name);
}
