#include <stdio.h>
#include "functions.h"


/* Payment menu */
int payment_selection(int is_guest) {
    int payment;

    if (is_guest == 1) {
        printf("\nGuest checkout uses Credit Card.\n");
        printf("1. Continue\n");
        printf("0. Cancel Checkout\n");
        printf("Choice: ");
        payment = get_int_choice();

        while (payment < 0 || payment > 1) {
            printf("Invalid choice. Try again: ");
            payment = get_int_choice();
        }

        return payment;
    }

    printf("\nChoose payment type:\n");
    printf("1. Credit Card\n");
    printf("2. Lobo Cash\n");
    printf("0. Cancel Checkout\n");
    printf("Choice: ");
    payment = get_int_choice();

    while (payment < 0 || payment > 2) {
        printf("Invalid choice. Try again: ");
        payment = get_int_choice();
    }

    return payment;
}