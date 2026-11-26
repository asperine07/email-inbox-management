#include "inbox.h"
/*
 * Foundation & Memory Management
 */

// I use this function to create a list that has only unread messages then return the head of it to use it in frontend part.
//The static keyword is to preserving the temp varaible value to use it again then update it.
inbox* list(inbox *new_head, Email email) {
    inbox *new;
    inbox *temp = new_head;
    new = (inbox*)malloc(sizeof(inbox));
    if(new == NULL) return NULL;
    new->email = email;
    new->next = NULL;
    if(new_head == NULL) {
        new_head = new;
    } else {
        while(temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new;
        temp = new;
    }
    return new_head;
}

bool is_empty(inbox *head) {
    if(head == NULL) return true;
    return false;
} 

// Return the head of the new unread list
inbox* unread_messages(inbox *head) {
    inbox *unread_head = NULL;
    while(head != NULL) {
        if(head->email.r_status == false) {
            unread_head = list(unread_head, head->email);
        }
        head = head->next;
    }
    return unread_head;
}

// Count total messages
int count_messages(inbox *head) {
    int count_total = 0;
    while(head != NULL) {
        count_total++;
        head = head->next;
    }
    return count_total;
}

// Count unread messages
int count_unread(inbox *head) {
    int count_unread = 0;
    while(head != NULL) {
        if(head->email.r_status == false) count_unread++;
        head = head->next;
    }
    return count_unread;
}
// Free All nodes
void free_memory(inbox **head) {
    inbox *temp;
    while(*head != NULL) {
    temp = *head;
    *head = (*head)->next;
    free(temp);
    temp = NULL;
    }
}
