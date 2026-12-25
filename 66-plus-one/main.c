#include <stdio.h>
#include <stdlib.h>

// You are given a large integer represented as an integer array digits, where each digits[i] is the ith digit of the integer. The digits are ordered from most significant to least significant in left-to-right order. The large integer does not contain any leading 0's.

// Increment the large integer by one and return the resulting array of digits.

// Example 1:

// Input: digits = [1,2,3]

// Output: [1,2,4]

// Explanation:

// The array represents the integer 123. Incrementing by one gives 123 + 1 = 124. The last digit is less than 9, so only it changes.

// Example 2:

// Input: digits = [4,3,2,1]

// Output: [4,3,2,2]

// Explanation:

// The array represents the integer 4321. Incrementing by one gives 4321 + 1 = 4322. The leading digits are untouched.

// Example 3:

// Input: digits = [9,9,9,9]

// Output: [1,0,0,0,0]

// Explanation:

// The array represents the integer 9999. Incrementing by one gives 9999 + 1 = 10000. Every 9 becomes 0 and carries one to the left, and the final carry adds a new leading 1, so the result is one digit longer.

// Example 4:

// Input: digits = [9]

// Output: [1,0]

// Explanation:

// The array represents the integer 9. Incrementing by one gives 9 + 1 = 10. This is the smallest case where the result is longer than the input.

int* plus_one(int *digits, int digit_size, int *result_size)
{
    int *new_arr = malloc((digit_size + 1) * sizeof (*new_arr));

    for (int a = 0; a < digit_size; a++)
    {
        new_arr[a] = digits[a];
    }

    new_arr[digit_size] = 0;

    for (int a = digit_size - 1; a >= 0; a--)
    {
        if (new_arr[a] < 9)
        {
            new_arr[a]++;
            *result_size = digit_size;
            return new_arr;
        }

        new_arr[a] = 0;
    }

    new_arr[0] = 1;
    *result_size = digit_size + 1;
    return new_arr;
}

int main()
{
    int result_size;
    int digits[] = { 1, 2, 3 };
    int *new_arr = plus_one(digits, 3, &result_size);

    for (int a = 0; a < result_size; a++)
    {
        printf("%d, ", new_arr[a]);
    }

    return 0;
}