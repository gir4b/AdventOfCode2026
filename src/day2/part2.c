// Author:       gir4b
// date:         2. 12. 2026
// translator:   gcc (Debian 14.2.0-19) 14.2.0
// assignment:   https://adventofcode.com/2026/day/2

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char* argv[]){

    if (argc != 2)
    {
        printf("Run program using command: ./part1 input.txt");
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        return 1;
    }

    char string[] = "roygbv";
    int list[6] = {0};
    char i;

    while((i = fgetc(file)) != EOF){
        list[strchr(string, i)-strchr(string, string[0])]++;
    }

    for (int i = 0; i<=5; i++){
        printf("%c - %d\n", string[i], list[i]);
    }

    printf("Result is: %d\n", 6*(list[0] + list[1] + list[2] + list[3] + list[4] + list[5])-5);
    
    return 0;
}