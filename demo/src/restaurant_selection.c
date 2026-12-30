#include <stdio.h>
#include "functions.h"


/* Restaurant selection */
int restaurant_selection(Restaurant restaurants[]) {
    int choice;
    int i;

    printf("\nChoose a location:\n");

    for (i = 0; i < NUM_RESTAURANTS; i++) {
        printf("%d. %s\n", i + 1, restaurants[i].rest_name);
    }

    printf("0. Return to Main Menu\n");
    printf("Choice: ");
    choice = get_int_choice();

    while (choice < 0 || choice > NUM_RESTAURANTS) {
        printf("Invalid choice. Try again: ");
        choice = get_int_choice();
    }

    if (choice == 0) {
        return -1;
    }

    return choice - 1;
}