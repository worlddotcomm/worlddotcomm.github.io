#include <stdio.h>
#include <string.h>
#include "functions.h"



//main function for running the program
int main(void) {
    User users[NUM_USERS] = {
        {"Brittany", "Church", 1214, 50.00, 0},
        {"Lucas", "Shultz", 2060, 50.00, 0},
        {"Gia", "Hamilton", 3071, 50.00, 0},
	    {"Anthony", "Di Mattina", 1234, 50.00, 0},
	    {"Sierra", "Tsosie", 1341, 50.00, 0}
    };

    Restaurant restaurants[NUM_RESTAURANTS] = {
        {1, "SUB", {
            {"Green Chile Cheeseburger", 8.99, 20},
            {"Fries", 3.49, 25},
            {"Soda", 1.99, 30},
            {"Breakfast Burrito", 5.99, 15}
        }, 4},

        {2, "Zimmerman Library", {
            {"Coffee", 2.99, 30},
            {"Espresso Shot", 1.50, 25},
            {"Lobo Energy Drink", 3.99, 20},
            {"Study Snack", 2.49, 35}
        }, 4},

        {3, "Dane Smith", {
            {"Candy", 1.50, 40},
            {"Fruit Cup", 3.25, 20},
            {"Yogurt", 2.75, 18},
            {"Protein Shake", 4.99, 15}
        }, 4}
    };

    int login_choice;
    int menu_choice;
    int id_entered;
    int user_index;
    int restaurant_index;
    int item_index;
    int cart_choice;
    int payment;

    User guest_user;
    User *current_user = NULL;

    printf("=====================================\n");
    printf(" Welcome to UNM Lobo Campus Cafe\n");
    printf("=====================================\n");

    login_choice = login_menu();

    if (login_choice == 3) {
        print_goodbye();
        return 0;
    }

    if (login_choice == 1) {
        printf("\nEnter your UNM ID: ");
        id_entered = get_int_choice();

        user_index = find_user_by_id(users, id_entered);

        if (user_index == -1) {
            printf("\nID not found. Continuing as guest.\n");

            do {
                int valid = 1;
                int k;
                printf("Enter your first name (letters only): ");
                scanf(" %74[^\n]", guest_user.first);
                for (k = 0; guest_user.first[k] != '\0'; k++) {
                    if (!((guest_user.first[k] >= 'a' && guest_user.first[k] <= 'z') ||
                          (guest_user.first[k] >= 'A' && guest_user.first[k] <= 'Z'))) {
                        valid = 0;
                    }
                }
                if (!valid || guest_user.first[0] == '\0') {
                    printf("Invalid name. Letters only, no spaces or numbers.\n");
                } else {
                    break;
                }
            } while (1);

            strcpy(guest_user.last, "Guest");
            guest_user.unm_id = 0;
            guest_user.balance = 0.00;
            guest_user.is_guest = 1;

            current_user = &guest_user;
        }
        else {
            current_user = &users[user_index];
            printf("\nWelcome, %s!\n", current_user->first);
        }
    }
    else if (login_choice == 2) {
        do {
            int valid = 1;
            int k;
            printf("\nEnter your first name (letters only): ");
            scanf(" %74[^\n]", guest_user.first);
            for (k = 0; guest_user.first[k] != '\0'; k++) {
                if (!((guest_user.first[k] >= 'a' && guest_user.first[k] <= 'z') ||
                      (guest_user.first[k] >= 'A' && guest_user.first[k] <= 'Z'))) {
                    valid = 0;
                }
            }
            if (!valid || guest_user.first[0] == '\0') {
                printf("Invalid name. Letters only, no spaces or numbers.\n");
            } else {
                break;
            }
        } while (1);

        strcpy(guest_user.last, "Guest");
        guest_user.unm_id = 0;
        guest_user.balance = 0.00;
        guest_user.is_guest = 1;

        current_user = &guest_user;
    }

    do {
        menu_choice = main_menu();

        if (menu_choice == 4) {
            print_goodbye();
            return 0;
        }

        if (menu_choice == 1) {
            CartItem cart[MAX_CART];
            int cart_count = 0;
            int quantity_wanted;
            double subtotal = 0.00;
	        double tip;
            double tax;
            double total;

            cart_choice = 1;

            while (cart_choice == 1 && cart_count < MAX_CART) {
                restaurant_index = restaurant_selection(restaurants);

                if (restaurant_index == -1) {
                    printf("\nReturning to main menu.\n");
                    break;
                }

                item_index = item_selection(&restaurants[restaurant_index]);

                if (item_index == -1) {
                    printf("\nReturning to main menu.\n");
                    break;
                }

                Inv_item *selected_item =
                    &restaurants[restaurant_index].items[item_index];

                Restaurant *selected_restaurant =
                    &restaurants[restaurant_index];

                printf("Enter quantity: ");
                quantity_wanted = get_int_choice();

                if (selected_item->quantity <= 0) {
                    printf("\nSorry, that item is sold out.\n");
                }
                else if (quantity_wanted <= 0) {
                    printf("Invalid quantity.\n");
                }
                else if (quantity_wanted > selected_item->quantity) {
                    printf("\nSorry, only %d of that item are available.\n",
                           selected_item->quantity);
                }
                else {
                    strcpy(cart[cart_count].item_name, selected_item->name);
                    strcpy(cart[cart_count].location_name,
                           selected_restaurant->rest_name);

                    cart[cart_count].price = selected_item->price;
                    cart[cart_count].quantity = quantity_wanted;

                    subtotal += selected_item->price * quantity_wanted;
                    selected_item->quantity -= quantity_wanted;
                    cart_count++;

                    printf("\nAdded to cart: %s x%d - $%.2f\n",
                           selected_item->name,
                           quantity_wanted,
                           selected_item->price * quantity_wanted);

                    printf("Current subtotal: $%.2f\n", subtotal);
                }

                cart_choice = cart_menu();
            }

            if (cart_count == 0) {
                printf("\nNo items were added to your cart.\n");
            }
            else if (cart_choice == 2) {
		        tip = get_tip_amount(subtotal);
                tax = subtotal * TAX_RATE;
                total = subtotal + tax + tip;

                printf("\n=====================================\n");
                printf("              CHECKOUT\n");
                printf("=====================================\n");
                printf("Subtotal: $%.2f\n", subtotal);
		        printf("Tip:      $%.2f\n", tip);
                printf("Tax:      $%.2f\n", tax);
                printf("Total:    $%.2f\n", total);

               do {
                  payment = payment_selection(current_user->is_guest);

                if (payment == 0) {
                    printf("\nCheckout canceled. Returning to main menu.\n");
                }
                else if (payment == 2 && total > current_user->balance) {
                    printf("\nSorry, you do not have enough Lobo Cash.\n");
                    printf("Current balance: $%.2f\n", current_user->balance);
                    printf("Total needed: $%.2f\n", total);
                    printf("Please choose a different payment method.\n");
                }
                else {
                    if (payment == 1) {
                        char card[20];

                        printf("Please enter your card number: ");
                        scanf(" %19[^\n]", card);
                        printf("Processing payment...\n");
                    }
                    else {
                        current_user->balance -= total;
                    }

                    print_itemized_receipt(current_user, cart, cart_count,
                                           subtotal, tax, tip, total, payment, stdout);
                    print_as_file(current_user, cart, cart_count,
                                           subtotal, tax, tip, total, payment);
                }
                } while (payment == 2 && total > current_user->balance);
            }
        }
        else if (menu_choice == 2) {
            if (current_user->is_guest == 1) {
                printf("\nGuest accounts do not have Lobo Cash balances.\n");
            }
            else {
                printf("\nCurrent Lobo Cash Balance: $%.2f\n",
                       current_user->balance);
            }
        }
        else if (menu_choice == 3) {
            double add_balance;

            if (current_user->is_guest == 1) {
                printf("\nGuest accounts do not have a Lobo Cash balance.\n");
            }
            else {
                printf("\nEnter the amount you would like to add to your balance: $");
                scanf("%lf", &add_balance);

                if (add_balance <= 0 || add_balance > 1000) {
                    printf("Invalid amount.\n");
                    printf("Value must be between $0.01 and $1000.00\n");
                    printf("Returning to main menu.\n");
                }
                else {
                    current_user->balance += add_balance;
                    printf("Balance updated successfully!\n");
                    printf("New Balance: $%.2f\n", current_user->balance);
                }
            }
        }

    } while (menu_choice != 4);

    print_goodbye();

    return 0;
}
