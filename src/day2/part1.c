// Author:       gir4b
// date:         2. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/2
// summary:

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int find_distance(char prev, char act, char *string)
{

    int distance = strchr(string, act) - strchr(string, prev);

    if (distance <= 0)
    {
        distance += 6;
    }

    return distance;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Run program using command: ./part1 input.txt");
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        return 1;
    }

    int distance = 0;
    char i;
    char prev = 'r';
    char string[] = "roygbv";

    while ((i = fgetc(file)) != EOF)
    {
        distance += find_distance(prev, i, string);
        prev = i;
    }

    printf("Distance is: %d\n", distance);

    return 0;
}