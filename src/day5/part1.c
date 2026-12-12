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
    NOP,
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

int operate(Operation on, int number)
{
    if (on.op == NOP)
        return number;
    if (on.op == SET_VALUE)
        return number * 10 + on.val1;
    if (on.op == MUL)
        return number * on.val1;
    if (on.op == DIV)
        return number / on.val1;
    if (on.op == REP)
    {
        char buf[32];
        snprintf(buf, sizeof(buf), "%d", number);
        for (int i = 0; buf[i] != '\0'; i++)
        {
            if (buf[i] == on.val1 + '0')
            {
                buf[i] = on.val2 + '0';
            }
        }
        return atoi(buf);
    }
    if (on.op == OCT)
    {
        char buf[32];
        snprintf(buf, sizeof buf, "%o", number);
        return atoi(buf);
    }
    if (on.op == BKSP)
    {
        return number / 10;
    }
    return 0;
}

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
            else
            {
                pos++;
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

    input_ops[count].op = NOP;
    count++;

    int ctr = 0;

    int numbers[1000];

    for (int i = 0; i < count; i++)
    {
        for (int j = 0; j < count; j++)
        {
            for (int k = 0; k < count; k++)
            {
                numbers[ctr] = operate(input_ops[i], operate(input_ops[j], operate(input_ops[k], 0)));
                ctr++;
            }
        }
    }
    for (int i = 0; i < ctr; i++)
    {
        printf("%d\n", numbers[i]);
    }

    //here i have all nubers in numbers[] list
    //making sum of unique numbers is not real challenge, so I created bash command using AI, which gives sum of that:
    //
    //./part1 input.txt >vystup.txt
    //awk '!videne[$1]++ { s += $1 } END { print s }' vystup.txt

    return 0;
}