// clear; gcc main.c -o main; ./main

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>

int read_line(const char *prompt, char *buffer, int size);
int read_number(const char *prompt, int min, int max);

int main()
{
    srand(time(NULL));
    const char *names[] = {"ROCK", "PAPER", "SCISSORS"};

    int computer_choice = (rand() % 3) + 1;

    printf("1. ROCK\n");
    printf("2. PAPER\n");
    printf("3. SCISSORS\n");
    int user_choice = read_number("Choose (1-3)", 1, 3);

    printf("Computer picked: %s\n", names[computer_choice]);

    if (user_choice == computer_choice)
    {
        printf("TIE\n");
    }
    else if ((user_choice == 1 && computer_choice == 3)
        || (user_choice == 2 && computer_choice == 1)
        || (user_choice == 3 && computer_choice == 2))
    {
        printf("You WON\n");
    }
    else
    {
        printf("You LOST\n");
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