#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inbox.h"

/*
 * MEMBER B: Insertion & Deletion Operations
 */

int nextId = 1;

void addMessage(List *list) {
    if (!list) return;
    // TODO: Member B - Prompt user for sender, subject, date
    // Create new node with malloc, assign nextId++, insert at head
    printf("[STUB] addMessage called.\n");
}

void insertAtEnd(List *list) {
    if (!list) return;
    // TODO: Member B - Insert at the end of the singly linked list
    printf("[STUB] insertAtEnd called.\n");
}

void insertAtPosition(List *list, int position) {
    if (!list) return;
    // TODO: Member B - Insert at specified 1-based index
    printf("[STUB] insertAtPosition called with position %d.\n", position);
}

void deleteMessage(List *list) {
    if (isEmpty(list)) {
        printf("[INFO] Inbox is empty. Nothing to delete.\n");
        return;
    }
    // TODO: Member B - Prompt for ID, find node, update links, free node
    printf("[STUB] deleteMessage called.\n");
}
