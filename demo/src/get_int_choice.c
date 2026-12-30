#include <stdio.h>
#include "functions.h"

/* Safely reads an integer menu choice */
int get_int_choice(void) {
    int choice;
    int result;

    result = scanf("%d", &choice);

    while (result != 1) {
        while (getchar() != '\n');
        printf("Invalid choice. Please enter a number: ");
        result = scanf("%d", &choice);
    }

    return choice;
}