#include <stdio.h>
#include <stdlib.h>
#include "inbox.h"

/*
 * MEMBER A: Skeleton & Foundation Operations
 */

List* createList(void) {
    List *list = (List*)malloc(sizeof(List));
    if (list) {
        list->head = NULL;
    }
    return list;
}

int isEmpty(const List *list) {
    return (list == NULL || list->head == NULL);
}

void displayAll(const List *list) {
    if (isEmpty(list)) {
        printf("[INFO] The inbox is empty.\n");
        return;
    }
    // TODO: Member A - Traverse list and display all messages
    printf("[STUB] displayAll called.\n");
}

void displayUnread(const List *list) {
    if (isEmpty(list)) {
        printf("[INFO] The inbox is empty.\n");
        return;
    }
    // TODO: Member A - Traverse list and display messages where read_status == UNREAD
    printf("[STUB] displayUnread called.\n");
}

int countMessages(const List *list) {
    if (isEmpty(list)) {
        return 0;
    }
    // TODO: Member A - Traverse and count total nodes
    return 0;
}

int countUnread(const List *list) {
    if (isEmpty(list)) {
        return 0;
    }
    // TODO: Member A - Traverse and count unread nodes
    return 0;
}

void freeMemory(List *list) {
    if (!list) return;
    Message *current = list->head;
    while (current) {
        Message *temp = current->next;
        free(current);
        current = temp;
    }
    free(list);
}
