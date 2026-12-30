#include <stdio.h>
#include "functions.h"


/* Item selection using pointer */
int item_selection(Restaurant *restaurant) {
    int choice;
    int i;

    printf("\nMenu for %s:\n", restaurant->rest_name);

    for (i = 0; i < restaurant->item_count; i++) {
        printf("%d. %s - $%.2f - Quantity: %d\n",
               i + 1,
               restaurant->items[i].name,
               restaurant->items[i].price,
               restaurant->items[i].quantity);
    }

    printf("0. Return to Main Menu\n");
    printf("Choice: ");
    choice = get_int_choice();

    while (choice < 0 || choice > restaurant->item_count) {
        printf("Invalid choice. Try again: ");
        choice = get_int_choice();
    }

    if (choice == 0) {
        return -1;
    }

    return choice - 1;
}