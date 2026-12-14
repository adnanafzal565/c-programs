// clear; gcc guessing-game.c -o guessing-game; ./guessing-game

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define MAX_LEVELS 3

int read_number(const char *prompt, int min, int max);
void save_data();
void view_data();

const char *file_name = "scores.txt";
const char *names[MAX_LEVELS] = {"Easy", "Medium", "Hard"};
int best[MAX_LEVELS] = {0, 0, 0};

int main()
{
    int max_numbers[MAX_LEVELS] = {50, 100, 500};
    int max_attempts[MAX_LEVELS] = {10, 8, 5};
    int games_played = 0;
    int games_won = 0;

    srand((unsigned int) time(NULL));

    while (1)
    {
        printf("1. Play game\n");
        printf("2. View scores\n");
        printf("3. Quit\n");

        int menu = read_number("Choose (1-3)", 1, 3);
        if (menu == -1 || menu == 3)
            break;

        if (menu == 2)
        {
            view_data();
            continue;
        }

        printf("Choose difficulty\n");

        for (int a = 0; a < MAX_LEVELS; a++)
            printf("%d: %s - Max number: %d - Attempts %d\n", (a + 1), names[a], max_numbers[a], max_attempts[a]);

        int choice = read_number("Select difficulty", 1, MAX_LEVELS);

        if (choice == -1)
            break;

        int level = choice - 1;
        int secret = rand() % max_numbers[level] + 1;
        int attempts = 0;
        int won = 0;
        int input_ended = 0;

        printf("Think a number between 1 and %d\n", max_numbers[level]);
        printf("You have %d attempts\n", max_attempts[level]);

        while (attempts <= max_attempts[level] && won == 0)
        {
            printf("Attempts left %d\n", max_attempts[level] - attempts);

            int guess = read_number("Your guess", 1, max_numbers[level]);
            if (guess == -1)
            {
                input_ended = 1;
                break;
            }

            attempts++;

            if (guess < secret)
                printf("Too low\n");
            else if (guess > secret)
                printf("Too high\n");
            else
                won = 1;
        }

        if (input_ended == -1)
            break;

        games_played++;

        if (won == 1)
        {
            games_won++;
            printf("You found the correct answer in %d attempts\n", attempts);

            if (best[level] == 0 || attempts < best[level])
            {
                best[level] = attempts;
                printf("New record for %s level\n", names[level]);
                save_data();
            }
        }
        else
            printf("Failed. Correct number was %d\n", secret);
    }
    
    return 0;
}

void view_data()
{
    FILE *file = fopen(file_name, "r");
    if (file)
    {
        char line[256];
        while (fgets(line, sizeof line, file) != NULL)
            printf("%s\n", line);
    }
    fclose(file);
}

void save_data()
{
    FILE *file = fopen(file_name, "w");
    if (file)
    {
        for (int a = 0; a < MAX_LEVELS; a++)
            fprintf(file, "%s = %d\n", names[a], best[a]);
    }
    fclose(file);
}

int read_number(const char *prompt, int min, int max)
{
    char line[64];

    while (1)
    {
        printf("%s\n", prompt);

        if (fgets(line, sizeof line, stdin) == NULL)
            return -1;

        char *newline = strchr(line, '\n');

        if (newline != NULL)
            *newline = '\0';
        else if (!feof(stdin))
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("The line was too long, please try again.");
            continue;
        }

        char *end;
        errno = 0;
        long value = strtol(line, &end, 10);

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