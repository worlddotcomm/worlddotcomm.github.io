#include <stdio.h>
#include "functions.h"



/* Login menu */
int login_menu(void) {
    int choice;

    printf("\n========= LOGIN MENU =========\n");
    printf("1. Student Login\n");
    printf("2. Continue as Guest\n");
    printf("3. Exit\n");
    printf("Choice: ");
    choice = get_int_choice();

    while (choice < 1 || choice > 3) {
        printf("Invalid choice. Try again: ");
        choice = get_int_choice();
    }

    return choice;
}