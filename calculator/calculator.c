// clear; gcc calculator.c -o calculator; ./calculator

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void save_history(double first_number, char operator, double second_number, double result)
{
    FILE *file = fopen("history.txt", "a");

    if (file)
    {
        fprintf(file, "%.10g %c %.10g = %.10g\n", first_number, operator, second_number, result);
        fclose(file);
    }
}

void display_history()
{
    FILE *file = fopen("history.txt", "r");

    if (file)
    {
        char line[256];

        while (fgets(line, sizeof line, file) != NULL)
        {
            printf("%s\n", line);
        }

        fclose(file);
    }
}

int main()
{
    char line[64];
    int choice = 0;
    double first_number = 0.0;
    double second_number = 0.0;

    bool running = true;

    while (running)
    {
        printf("1. Add\n");
        printf("2. Subtract\n");
        printf("3. Multiply\n");
        printf("4. Divide\n");
        printf("5. Reminder\n");
        printf("6. History\n");
        printf("7. Exit\n");

        fgets(line, sizeof line, stdin);
        choice = (int) strtol(line, NULL, 10);

        if (choice >= 1 && choice <= 4)
        {
            printf("Enter first number: ");
            fgets(line, sizeof line, stdin);
            first_number = strtod(line, NULL);

            printf("Enter second number: ");
            fgets(line, sizeof line, stdin);
            second_number = strtod(line, NULL);
        }

        switch (choice)
        {
            case 1:
            {
                double result = first_number + second_number;
                printf("Result: %.10g\n", result);
                save_history(first_number, '+', second_number, result);
                break;
            }

            case 2:
            {
                double result = first_number - second_number;
                printf("Result: %.10g\n", result);
                save_history(first_number, '-', second_number, result);
                break;
            }

            case 3:
            {
                double result = first_number * second_number;
                printf("Result: %.10g\n", result);
                save_history(first_number, '*', second_number, result);
                break;
            }

            case 4:
            {
                double result = first_number / second_number;
                printf("Result: %.10g\n", result);
                save_history(first_number, '/', second_number, result);
                break;
            }

            case 5:
            {
                long long a, b;

                printf("Enter first whole number: ");
                fgets(line, sizeof line, stdin);
                a = strtoll(line, NULL, 10);

                printf("Enter second whole number: ");
                fgets(line, sizeof line, stdin);
                b = strtoll(line, NULL, 10);

                long long result = a % b;
                printf("Result: %lld\n", result);
                save_history(first_number, '%', second_number, result);
                break;
            }

            case 6:
                display_history();
                break;

            case 7:
                running = false;
                break;

            default:
                printf("Invalid input\n");
                break;
        }
    }

    return 0;
}