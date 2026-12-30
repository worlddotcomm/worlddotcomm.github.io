#include <stdio.h>
#include "functions.h"

/* Cart menu after each item */
int cart_menu(void) {
    int choice;

    printf("\nWhat would you like to do next?\n");
    printf("1. Add another item\n");
    printf("2. Checkout\n");
    printf("Choice: ");
    choice = get_int_choice();

    while (choice < 1 || choice > 2) {
        printf("Invalid choice. Try again: ");
        choice = get_int_choice();
    }

    return choice;
}