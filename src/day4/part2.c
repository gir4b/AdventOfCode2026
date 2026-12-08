// Author:       gir4b
// date:         8. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/4

// AI helped me to fix algorithm on lines 33 to 44 and find minor bugs

#include <stdio.h>
#include <string.h>

#define STRLEN 65536

int get_instruction_count(char string[STRLEN])
{
    int len = strlen(string);

    char dif_count[STRLEN];
    char pis;
    int step;

    for (int i = 0; i < len; i++)
    {
        step = i + 1;
        memset(dif_count, '_', sizeof(dif_count));
        for (int j = 0; j <= i; j++)
        {

            for (int pos = j; pos < len; pos += step)
            {

                char pis = string[pos];

                if (pis == '?')
                {
                    continue;
                }
                else if (dif_count[j] == '_')
                {
                    dif_count[j] = pis;
                }
                else if (dif_count[j] != pis)
                {
                    dif_count[j] = '#';
                }
            }
        }

        if (strchr(dif_count, '#') == NULL)
        {
            return i + 1;
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Run program using: ./part1 input.txt");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        return 1;
    }

    int count = 0;
    char string[16];

    char buffer[STRLEN];



    while (fgets(string, 16, file) != NULL)
    {
        // line 73 is made by AI:
        string[strcspn(string, "\r\n")] = '\0';
        strcat(buffer, string);
    }

    printf("result is: %d\n", get_instruction_count(buffer));

    return 0;
}