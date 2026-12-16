// clear; gcc main.c -o main; ./main

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <time.h>
#include <ctype.h>
#include <stdbool.h>

int read_line(const char *prompt, char *buffer, int size);
int read_number(const char *prompt, int min, int max);

#include "main.h"

int main()
{
    srand((unsigned int) time(NULL));
    const char *filename = "passwords.txt";
    int menu;

    while (1)
    {
        printf("\n1. Generate password\n");
        printf("2. List passwords\n");
        printf("3. Search password\n");
        printf("4. Quit\n");

        menu = read_number("Choose (1-4)", 1, 4);
        if (menu == -1 || menu == 4)
            break;

        switch (menu)
        {
            case 1:
            {
                char *password = generate();
                bool save_password = read_number("Save password? (0 = No, 1 = Yes)", 0, 1);
                if (save_password)
                {
                    char domain[64], email[64];
                    read_line("Enter domain", domain, sizeof domain);
                    read_line("Enter email", email, sizeof email);
                    save_password_in_file(filename, domain, email, password);
                }
                break;
            }

            case 2:
                list_passwords(filename);
                break;

            case 3:
            {
                char search[100];
                read_line("Search by domain or email", search, sizeof search);
                search_password(filename, search);
                break;
            }
        }
    }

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