#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>

int read_line(const char *prompt, char *buffer, int size);
int read_number(const char *prompt, int min, int max);

volatile sig_atomic_t p_running = 1;
#include "program.h"

int main()
{
    signal(SIGINT, handle_exit);
    signal(SIGTSTP, handle_exit);

    file = fopen(filename, "a+");

    while (p_running)
    {
        printf("1. Add user\n");
        printf("2. List users\n");
        printf("3. Find user by ID\n");
        printf("4. Find user by name\n");
        printf("5. Find user by email\n");
        printf("6. Update user\n");
        printf("7. Delete user\n");
        printf("8. Exit\n");

        int menu = read_number("Choose (1-8)", 1, 8);
        if (menu == -1 || menu == 8)
        {
            p_running = 0;
            break;
        }

        switch (menu)
        {
            case 1:
                add_user();
                break;

            case 2:
                list_users();
                break;

            case 3:
                find_user_by_id();
                break;

            case 4:
                find_user_by_name();
                break;

            case 5:
                find_user_by_email();
                break;

            case 6:
                update_user();
                break;

            case 7:
                delete_user();
                break;

            default:
                printf("Invalid input\n");
                break;
        }
    }

    close_app();
    return 0;
}

int read_line(const char *prompt, char *buffer, int size)
{
    while (1)
    {
        printf("%s: ", prompt);

        if (fgets(buffer, size, stdin) == NULL)
            return -1;

        char *newline = strchr(buffer, '\n');

        if (newline != NULL)
        {
            *newline = '\0';
            return 1;
        }

        if (feof(stdin))
            return 1;

        int ch;
        int extra = 0;
        while ((ch = getchar()) != '\n' && ch != EOF)
            extra = 1;

        if (extra == 0)
            return 1;

        printf("The line was too long, please try again.");
    }

    return 0;
}

int read_number(const char *prompt, int min, int max)
{
    char line[64];

    while (1)
    {
        if (read_line(prompt, line, sizeof line) == 0)
            return -1;

        char *end = NULL;
        errno = 0;
        long value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t')
            end++;

        if (end == line
            || *end != '\0'
            || errno == ERANGE
            || value < min
            || value > max)
        {
            printf("Please enter number between %d and %d\n", min, max);
            continue;
        }

        return (int) value;
    }

    return -1;
}