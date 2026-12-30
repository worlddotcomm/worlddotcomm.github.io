#include <stdio.h>
#include "functions.h"

/* Tipping function */
double get_tip_amount(double subtotal){
	int choice;
	double tip = 0;

	printf("\nWould you like to add a tip?\n");
	printf("1. 15%% ($%.2f)\n", subtotal * 0.15);
	printf("2. 18%% ($%.2f)\n", subtotal * 0.18);
	printf("3. 20%% ($%.2f)\n", subtotal * 0.20);
	printf("4. Custon Amount\n");
	printf("5. No Tip\n");
	printf("Choice: ");

	if (scanf("%d", &choice) != 1){
		while (getchar() != '\n');
		return 0;
	}

	switch(choice){
		case 1: tip = subtotal * 0.15; break;
		case 2: tip = subtotal * 0.18; break;
		case 3: tip = subtotal * 0.20; break;
		case 4: printf("Enter amount: $");
			scanf("%lf", &tip);
			if (tip < 0) {
				printf("Invalid tip. Setting tip to $0.00.\n");
				tip = 0;
			}
			break;
		default: tip = 0; break;
	}
	return tip;
}
