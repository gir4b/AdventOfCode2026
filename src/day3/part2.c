// Author:       gir4b
// date:         4. 12. 2026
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

    bool table[150][150] = {0};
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
                // After strugling with wrong answers I used AI to find the bug.
                // Problem was strict rule for valid squares and in one version acces outside of table.
                // I got answers like 1864, 2002, 1582

                // My original code in comments:
                // int size = min(141 - j, 141 - i);
                // for (int k = 1; k < size; k++)

                for (int k = 1; i + k <= 140; k++)
                {
                    for (int l = 0; l < k; l++)
                    {
                        // there originally was not " j + k - l <= 140"
                        if (j - l >= 0 && j + k - l <= 140 && table[i + l][j + k - l] && table[i + k][j + k - 2 * l] && table[i + k - l][j - l])
                        {
                            squares_count++;
                        }
                    }
                }
            }
        }
    }
    printf("result is: %d\n", squares_count);
    return 0;
}