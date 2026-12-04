// Author:       gir4b
// date:         3. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/3

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define min(a, b) ((a) < (b) ? (a) : (b))

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Run program using: ./part1 input.txt\n");
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        return 1;
    }

    bool table[141][141] = {0};
    char i;
    int riadok = 0;
    int stlpec = 0;
    while ((i = fgetc(file)) != EOF)
    {
        // printf("%c", i);
        if (i == '\n')
        {
            riadok++;
            stlpec = 0;
        }
        else if (i == '.')
        {
            table[riadok][stlpec] = false;
            stlpec++;
        }
        else if (i == '#')
        {

            table[riadok][stlpec] = true;
            stlpec++;
        }
    }

    int squares_count = 0;

    for (int i = 0; i <= 140; i++)
    {
        for (int j = 0; j <= 140; j++)
        {
            if (table[i][j])

            {

                for (int k = 1; k < min(141 - j, 141 - i); k++)
                {
                    if (table[i][j + k] && table[i + k][j] && table[i + k][j + k])
                    {

                        squares_count++;
                    }
                }
            }
        }
    }
    printf("result is: %d\n", squares_count);
    return 0;
}