#include <stdio.h>
#include <stdlib.h>
#include "inbox.h"

/*
 * MEMBER D: Sorting Operations
 */

void sortByDateAsc(List *list) {
    if (isEmpty(list) || list->head->next == NULL) {
        return; // 0 or 1 element is already sorted
    }
    // TODO: Member D - Bubble sort or insertion sort on linked list
    printf("[STUB] sortByDateAsc called.\n");
}

void sortByDateDesc(List *list) {
    if (isEmpty(list) || list->head->next == NULL) {
        return;
    }
    // TODO: Member D - Sort from newest to oldest
    printf("[STUB] sortByDateDesc called.\n");
}

void sortByDate(List *list) {
    if (isEmpty(list)) {
        printf("[INFO] Inbox is empty. Nothing to sort.\n");
        return;
    }

    int order = 0;
    printf("\nChoose sorting order:\n");
    printf("1. Oldest to Newest (Ascending)\n");
    printf("2. Newest to Oldest (Descending)\n");
    printf("Choice: ");

    if (scanf("%d", &order) == 1) {
        if (order == 1) {
            sortByDateAsc(list);
            printf("[SUCCESS] Sorted from oldest to newest.\n");
        } else if (order == 2) {
            sortByDateDesc(list);
            printf("[SUCCESS] Sorted from newest to oldest.\n");
        } else {
            printf("[WARNING] Invalid choice. Sorting aborted.\n");
        }
    }
}
