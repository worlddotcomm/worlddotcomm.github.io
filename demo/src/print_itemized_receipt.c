#include <stdio.h>
#include "functions.h"

/* Prints itemized receipt */
void print_itemized_receipt(User *user, CartItem cart[], int cart_count,
                            double subtotal, double tax, double tip, double total,
                            int payment, FILE *out) {

    int i;

    fprintf(out, "\n====================================\n");
    fprintf(out, "              RECEIPT\n");
    fprintf(out, "====================================\n");
    fprintf(out, "Customer: %s %s\n", user->first, user->last);
    fprintf(out, "------------------------------------\n");

    for (i = 0; i < cart_count; i++) {
        fprintf(out, "%d. %-18s x%d   $%6.2f\n",
                i + 1,
                cart[i].item_name,
                cart[i].quantity,
                cart[i].price * cart[i].quantity);

        fprintf(out, "   Location: %s\n", cart[i].location_name);
    }

    fprintf(out, "------------------------------------\n");
    fprintf(out, "Subtotal:      $%.2f\n", subtotal);
    fprintf(out, "Tax:           $%.2f\n", tax);
    fprintf(out, "Tip:           $%.2f\n", tip);
    fprintf(out, "Total:         $%.2f\n", total);

    if (payment == 1) {
        fprintf(out, "Payment Method: Credit Card\n");
    }
    else {
        fprintf(out, "Payment Method: Lobo Cash\n");
        fprintf(out, "Remaining Balance: $%.2f\n", user->balance);
    }

    fprintf(out, "====================================\n");
}
