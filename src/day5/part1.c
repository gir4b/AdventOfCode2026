// Author:       gir4b
// date:         12. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/5
// this is hard as f*ck

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef enum
{
    SET_VALUE,
    MUL,
    DIV,
    REP,
    OCT,
    BKSP
} operation_t;

typedef struct operation
{
    operation_t op;
    int val1;
    int val2;
} Operation;

#define OP_COUNT 10

int main(int argc, char *argv[])
{

    if (argc != 2)
    {
        printf("Run program using: ./part1 input.txt\n");
        return 1;
    }

    char input[6 * OP_COUNT];

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("file failure\n");
        return 1;
    }

    if (fgets(input, sizeof(input), file) == NULL)
    {
        printf("copy failure\n");
        return 1;
    }

    // printf("%s",input);

    // načitanie príkazov do zoznamu

    Operation input_ops[OP_COUNT];
    int pos = 0;
    int state = 0;
    int count = 0;
    while (input[pos] != '\0' && count < OP_COUNT)
    {
        switch (state)
        {
        case 0:
            if (input[pos] == ' ')
            {
                pos += 1;
                break;
            }
            else if (input[pos] == '[')
            {
                pos += 1;
                state = 1;
                break;
            }
            else{
                pos ++;
                break;
            }
        case 1:
            if (input[pos] == 'o')
            {
                input_ops[count].op = OCT;
                count++;
                state = 0;
                pos += 4;
            }
            else if (input[pos] == 'b')
            {
                input_ops[count].op = BKSP;
                count++;
                state = 0;
                pos += 5;
            }
            else if (input[pos] == '*')
            {
                input_ops[count].op = MUL;
                input_ops[count].val1 = input[pos + 1] - '0';
                count++;
                state = 0;
                pos += 3;
            }
            else if (input[pos] == '/')
            {
                input_ops[count].op = DIV;
                input_ops[count].val1 = input[pos + 1] - '0';
                count++;
                state = 0;
                pos += 3;
            }
            else if (input[pos + 1] == ']')
            {
                input_ops[count].op = SET_VALUE;
                input_ops[count].val1 = input[pos] - '0';
                count++;
                state = 0;
                pos += 2;
            }
            else
            {
                input_ops[count].op = REP;
                input_ops[count].val1 = input[pos] - '0';
                input_ops[count].val2 = input[pos + 3] - '0';
                count++;
                state = 0;
                pos += 5;
            }
        }
    }
    printf("%d\n", input_ops[8].val2);

    return 0;
}