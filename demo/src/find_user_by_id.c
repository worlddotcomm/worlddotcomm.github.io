#include <stdio.h>
#include "functions.h"

/* Finds student account by UNM ID */
int find_user_by_id(User users[], int id) {
    int i;

    for (i = 0; i < NUM_USERS; i++) {
        if (users[i].unm_id == id) {
            return i;
        }
    }

    return -1;
}