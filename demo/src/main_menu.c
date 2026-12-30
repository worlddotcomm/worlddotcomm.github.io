#include <stdio.h>
#include "functions.h"  

/* Main menu */
int main_menu(void) {
    int choice;

    printf("\n========= MAIN MENU =========\n");
    printf("1. Place an Order\n");
    printf("2. Check Balance\n");
    printf("3. Add to Balance\n");
    printf("4. Exit\n");
    printf("Choice: ");
    choice = get_int_choice();

    while (choice < 1 || choice > 4) {
        printf("Invalid choice. Try again: ");
        choice = get_int_choice();
    }

    return choice;
}
