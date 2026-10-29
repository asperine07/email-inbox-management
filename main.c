#include <stdio.h>
#include <stdlib.h>
#include "inbox.h"

int main(void) {
    List *inbox = createList();
    if (!inbox) {
        fprintf(stderr, "[ERROR] Memory allocation failed while creating list.\n");
        return EXIT_FAILURE;
    }

    printf("Starting Email Inbox Management System...\n");
    mainMenu(inbox);

    freeMemory(inbox);
    return EXIT_SUCCESS;
}
