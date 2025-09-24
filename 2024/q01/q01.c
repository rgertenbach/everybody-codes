#include <stdio.h>
#include <stdlib.h>

#define MAXLEN 10000
#define NOT_A_MONSTER -1

int potions(char const c)
{
    switch (c) {
        case 'A': return 0;
        case 'B': return 1;
        case 'C': return 3;
        case 'D': return 5;
        default: return NOT_A_MONSTER;
    }
}

int
part1(char const * const enemies)
{
    int total = 0;
    for (size_t i = 0; enemies[i] != '\0'; ++i) {
        total += potions(enemies[i]);  // All monsters.
    }
    return total;
}

int
part2(char const * const enemies)
{
    int total = 0;
    for (size_t i = 0; enemies[i] != '\0'; i += 2) {
        int m1 = potions(enemies[i]);
        int m2 = potions(enemies[i + 1]);
        int encountered = 0;
        if (m1 != NOT_A_MONSTER) {
            encountered++;
            total += m1;
        }
        if (m2 != NOT_A_MONSTER) {
            encountered++;
            total += m2;
        }
        if (encountered == 2) {total += 2;}
    }
    return total;
}

int
part3(char const * const enemies)
{
    int total = 0;
    for (size_t i = 0; enemies[i] != '\0'; i += 3) {
        int m1 = potions(enemies[i]);
        int m2 = potions(enemies[i + 1]);
        int m3 = potions(enemies[i + 2]);
        int encountered = 0;
        if (m1 != NOT_A_MONSTER) {
            encountered++;
            total += m1;
        }
        if (m2 != NOT_A_MONSTER) {
            encountered++;
            total += m2;
        }
        if (m3 != NOT_A_MONSTER) {
            encountered++;
            total += m3;
        }
        if (encountered == 3) {total += 6;}
        else if (encountered == 2) {total += 2;}
    }
    return total;
}

int
main(void)
{
    FILE * file1 = fopen("input1.txt", "r");
    if (!file1) { return 1; }
    char * input1 = malloc(MAXLEN);
    fgets(input1, MAXLEN, file1); 
    printf("%d\n", part1(input1));

    FILE * file2 = fopen("input2.txt", "r");
    if (!file2) { return 2; }
    char * input2 = malloc(MAXLEN);
    fgets(input2, MAXLEN, file2); 
    printf("%d\n", part2(input2));

    FILE * file3 = fopen("input3.txt", "r");
    if (!file3) { return 3; }
    char * input3 = malloc(MAXLEN);
    fgets(input3, MAXLEN, file3); 
    printf("%d\n", part3(input3));
}
