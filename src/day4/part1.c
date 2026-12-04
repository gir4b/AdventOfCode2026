// Author:       gir4b
// date:         4. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/4

#include <stdio.h>
#include <string.h>

#define STRLEN 10

int get_instruction_count(char string[STRLEN]){
    int len = strlen(string);
    for (int i = 0; i<len)

}

int main(int argc, char *argv[])
{
    if (argv != 2)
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

    char string[STRLEN];
    while((fgets(string, STRLEN, file)) != EOF){
        count += get_instruction_count(string);
    }
    printf("result is: %d\n", count);
    return 0;

}