// clear; clang c.c -o main; ./main
// or
// clear; gcc c.c -o main; ./main

#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "c.h"

// static const int N = 5;

// #define bool int
// #define true 1
// #define false 0

// #define ROWS 5
// #define COLS 2

int main(int argc, char *argv[])
{
	math_expressions();
	// calculate_gross_salary();
	// calculate_area_circumference();

    // int *ptr = malloc(10 * sizeof *ptr);
    // if (ptr == NULL)
    // {
    //     return 0;
    // }

    // ptr[0] = 10;
    // ptr[9] = 100;

    // int *temp = realloc(ptr, 100 * sizeof *ptr);
    // if (temp == NULL)
    // {
    //     free(ptr);
    //     ptr = NULL;
    //     return 0;
    // }

    // ptr = temp;
    // ptr[50] = 150;

    // printf("%d, %d, %d\n", ptr[0], ptr[9], ptr[50]);

    // printf("\033[31mRed text\033[0m\n");
    // printf("\033[32mGreen text\033[0m\n");
    // printf("\033[33mYellow text\033[0m\n");
    // printf("\033[34mBlue text\033[0m\n");
    // printf("\033[35mMagenta text\033[0m\n");
    // printf("\033[36mCyan text\033[0m\n");

    // printf("\033[41m Red background \033[0m\n");
    // printf("\033[42m Green background \033[0m\n");
    // printf("\033[43m Yellow background \033[0m\n");
    // printf("\033[44m Blue background \033[0m\n");

    // printf("\033[1mBold text\033[0m\n");
    // printf("\033[4mUnderlined text\033[0m\n");
    // printf("\033[1;32mBold green text\033[0m\n");
    // printf("\033[1;31mError: Something went wrong!\033[0m\n");

    // printf("\033[38;2;255;100;50mCustom orange text\033[0m\n");
    // printf("\033[48;2;30;30;30mCustom background\033[0m\n");

    // if (argc > 1)
    //     printf("%s\n", argv[1]);

    // int a = 10;
    // int *p = &a;

    // printf("%p\n", (void*) p);
    // printf("%d\n", *p);

    // read_file("fb-groups.txt");

    // FILE *file = fopen("odd.txt", "r");
    // if (file)
    // {
    //     char c;
    //     while ((c = getc(file)) != EOF)
    //         if (c != '\n')
    //             printf("%c\n", c);
    // }

    // struct Node *head = NULL;

    // insert_at_beginning(&head, 10);
    // insert_at_beginning(&head, 20);
    // insert_at_beginning(&head, 30);
    // insert_at_end(&head, 40);
    // insert_at_position(&head, 50, 2);

    // print_list(head);

    // printf("Reversing the linked list now...\n");

    // reverse_list(&head);
    // print_list(head);

    // int arr[ROWS][COLS] = {
    //     {0, 1}, {1, 2}, {2, 3}, {3, 4}, {4,5}
    // };

    // for (int a = 0; a < ROWS; a++)
    //     for (int b = 0; b < COLS; b++)
    //         printf("%d\n", arr[a][b]);

    // char *c = get_file_name("C:/Users/Adnan/image.jpg");
    // printf("%s\n", c);

    // char ch = 'z';
    // char *str = "Adnan Afzal";

    // char *c = strchr(str, ch);
    // printf("%td\n", c-str);

    // char *str = "Today is 16 November, 2026";
    // int date, year;

    // sscanf(str, "Today is %2d November, %4d", &date, &year);
    // printf("Date = %d, Year = %d\n", date, year);

    // size_t n = sizeof("Hello world");
    // printf("%zu\n", n);

    // bool a = 10 > 5;
    // if (a)
    // {
    //     puts("10 less than 5");
    // }

    // bool x = 10 > 5;
    // if (x)
    //     printf("10 is less than 5\n ");

    // int arr[] = { 2, 4, 6, 8, 10 };
    // int *ptr = arr;

    // for (int a = 0; a < N; a++)
    // {
    //     printf("%d\n", ptr[a]);
    //     // printf("%d\n", *(arr + a));
    // }

    // printf("%s\n", name_for_value());

    // char a = 'a';
    // printf("%zu\n", sizeof(a));

    // User user;
    // user.x = 10;
    // user.y = 20;

    // printf("%d %d\n", user.x, user.y);

    // int x = 42;
    // int y = 42;

    // printf("%d\n", (x *= 2, y));

    // bit_pattern();
    // write_even_odd_file();

    // int x = 10;
    // int *p_x = &x;
    // printf("%d\n", *p_x);

    // const char* str = "Hello" " " "world";
    // printf("%s\n", str);

    // puts("Hello world");
    // uint32_t u32 = 32;
    // uint8_t u8 = 8;
    // int64_t i64 = -65;

    // signed char c = 127;
    // signed short int ssi = 128;

    // printf("%d\n", INT_MAX);

    // double d = 3e2;
    // printf("%f\n", d);

    return 0;
}
