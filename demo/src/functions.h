/*=========================================================
    ECE 131L - Programming Lab Project
    Final Project: UNM Campus Cafe Ordering System

    Features:
    - Student login or guest checkout
    - Main menu
    - Cart system with quantity selection
    - Checkout option
    - Itemized receipt
    - Optional tip
    - Credit Card or Lobo Cash payment
    - Add to Lobo Cash balance
    - Safer integer menu input
=========================================================*/

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX_NAME 75
#define MAX_ITEMS 5
#define NUM_USERS 5
#define NUM_RESTAURANTS 3
#define MAX_CART 20
#define TAX_RATE 0.07875

// define structs for users, restaurants, inventory items, and cart items
typedef struct {
    char name[MAX_NAME];
    double price;
    int quantity;
} Inv_item;

typedef struct {
    int rest_id;
    char rest_name[MAX_NAME];
    Inv_item items[MAX_ITEMS];
    int item_count;
} Restaurant;

typedef struct {
    char first[MAX_NAME];
    char last[MAX_NAME];
    int unm_id;
    double balance;
    int is_guest;
} User;

typedef struct {
    char item_name[MAX_NAME];
    char location_name[MAX_NAME];
    double price;
    int quantity;
} CartItem;


// function prototypes
int login_menu(void);
int main_menu(void);
int find_user_by_id(User users[], int id);
int restaurant_selection(Restaurant restaurants[]);
int item_selection(Restaurant *restaurant);
int cart_menu(void);
double get_tip_amount(double subtotal);
int payment_selection(int is_guest);
int get_int_choice(void);
void print_itemized_receipt(User *user, CartItem cart[], int cart_count,
                            double subtotal, double tax, double tip, double total,
                            int payment, FILE *out);
void print_as_file(User *user, CartItem cart[], int cart_count,
                   double subtotal, double tax, double tip, double total,
                   int payment);
void print_goodbye(void);


#endif
