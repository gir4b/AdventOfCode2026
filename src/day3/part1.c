// Author:       gir4b
// date:         3. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/2

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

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

    bool table[140][140] = {0};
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
}