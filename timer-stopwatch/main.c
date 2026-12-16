// clear; gcc main.c -o main; ./main

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>
#include <sys/select.h>
#include <termios.h>

int read_line(const char *prompt, char *buffer, int size);
int read_number(const char *prompt, int min, int max);

#include "main.h"

int main(int argc, char *argv[])
{
    while (1)
    {
        printf("\n1. Timer\n");
        printf("2. Stopwatch\n");
        printf("3. Quit\n");

        int menu = read_number("Choose (1-3)", 1 , 3);
        if (menu == -1 || menu == 3)
            break;

        switch (menu)
        {
            case 1:
                timer();
                break;

            case 2:
                stopwatch();
                break;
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