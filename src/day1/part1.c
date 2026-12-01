// Author:       gir4b
// date:         1. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/1
// summary:      find three most frequently used numbers in dataset and multiply them

#include <stdio.h>
#include <stdlib.h>

static int highest_number(int *array, int length)
{
    int highest = 0;
    int pos = 0;

    for (int i = 0; i < length; i++)
    {
        if (array[i] > highest)
        {
            highest = array[i];
            pos = i;
        }
    }

    array[pos] = 0;

    return pos;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Run program using: ./main input.txt\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        return 1;
    }

    int numbers[1000] = {0};
    char line[5];

    while (fgets(line, sizeof(line), file) != NULL)
    {
        numbers[atoi(line)]++;
    }

    int first = highest_number(numbers, 1000);
    int second = highest_number(numbers, 1000);
    int third = highest_number(numbers, 1000);

    printf("Multiplication of three most common number is: %d\n", first * second * third);

    return 0;
}