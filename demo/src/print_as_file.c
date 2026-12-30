#include <stdio.h>
#include <stdlib.h>
#include "functions.h"

void print_as_file(User *user, CartItem cart[], int cart_count,
                   double subtotal, double tax, double tip, double total,
                   int payment) {

    char filename[150];

    system("mkdir -p receipts");

    sprintf(filename, "receipts/%s_%s_past_orders.txt", user->first, user->last);

    /* open the file for writing, fp is a file pointer
       if the file does not exist, fopen will create it */

    FILE *fp = fopen(filename, "w");

    if (fp != NULL) {

        /* call print_itemized_receipt and pass fp instead of stdout
           this sends the receipt to the file instead of the screen */
        print_itemized_receipt(user, cart, cart_count,
                               subtotal, tax, tip, total,
                               payment, fp);

        /* always close the file when done writing */
        fclose(fp);

    } else {
        /* if fopen failed, let the user know */
        printf("Error opening file.\n");
    }
}
