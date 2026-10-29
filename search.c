#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inbox.h"

/*
 * MEMBER C: Search, Modification & Interactive CLI Menu
 */

void searchBySender(const List *list) {
    if (isEmpty(list)) {
        printf("[INFO] Inbox is empty.\n");
        return;
    }
    // TODO: Member C - Prompt sender name, traverse and match
    printf("[STUB] searchBySender called.\n");
}

void searchBySubject(const List *list) {
    if (isEmpty(list)) {
        printf("[INFO] Inbox is empty.\n");
        return;
    }
    // TODO: Member C - Prompt keyword, search with strstr()
    printf("[STUB] searchBySubject called.\n");
}

void markAsRead(List *list) {
    if (isEmpty(list)) {
        printf("[INFO] Inbox is empty.\n");
        return;
    }
    // TODO: Member C - Prompt ID, locate message, set read_status = READ
    printf("[STUB] markAsRead called.\n");
}

void modifyMessage(List *list) {
    if (isEmpty(list)) {
        printf("[INFO] Inbox is empty.\n");
        return;
    }
    // TODO: Member C - Prompt ID, update sender/subject/date
    printf("[STUB] modifyMessage called.\n");
}

void mainMenu(List *list) {
    int choice = 0;
    do {
        printf("\n=====================================\n");
        printf("       EMAIL INBOX MANAGEMENT        \n");
        printf("=====================================\n");
        printf("1.  Add a message\n");
        printf("2.  Delete a message\n");
        printf("3.  Search by sender\n");
        printf("4.  Search by subject\n");
        printf("5.  Mark a message as read\n");
        printf("6.  Display all messages\n");
        printf("7.  Display unread messages\n");
        printf("8.  Sort messages by date\n");
        printf("9.  Count messages (Total & Unread)\n");
        printf("10. Exit program\n");
        printf("-------------------------------------\n");
        printf("Enter your choice (1-10): ");

        if (scanf("%d", &choice) != 1) {
            printf("[ERROR] Invalid input. Please enter a number.\n");
            // Clear input buffer
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:  addMessage(list); break;
            case 2:  deleteMessage(list); break;
            case 3:  searchBySender(list); break;
            case 4:  searchBySubject(list); break;
            case 5:  markAsRead(list); break;
            case 6:  displayAll(list); break;
            case 7:  displayUnread(list); break;
            case 8:  sortByDate(list); break;
            case 9:
                printf("[INFO] Total messages: %d\n", countMessages(list));
                printf("[INFO] Unread messages: %d\n", countUnread(list));
                break;
            case 10:
                printf("[INFO] Exiting and freeing memory...\n");
                break;
            default:
                printf("[WARNING] Invalid choice! Choose between 1 and 10.\n");
                break;
        }
    } while (choice != 10);
}
