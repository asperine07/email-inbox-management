#include "inbox.h"

/*
 * Search & Modification
 */

// List to create the emails was sending by a sender
inbox* search_sender_list(inbox *new_head, Email email) {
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

// List to create the emails of the same subject 
inbox* search_subject_list(inbox *new_head, Email email) {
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

// Create the list of emails was sending by the same sender and return the head of it. 
// Should free that new head after using it by free_memory(&new_head)
inbox* search_by_sender(inbox *head, char sender_name[32]) {
    inbox *sender_head = NULL;
    while(head != NULL) {
        if(strcmp(head->email.s_name, sender_name) == 0) {
            sender_head = search_sender_list(sender_head, head->email);
        }
        head = head->next;
    }
    return sender_head;
}

// Create the list of emails of smae subjects and return the head of it.
// Should free that new head using free_memory(&new_head)
inbox* search_by_subject(inbox *head, char subject[32]) {
    inbox *subject_head = NULL;
    while(head != NULL) {
        if(strcmp(head->email.subject, subject) == 0) {
            subject_head = search_subject_list(subject_head, head->email);
        }
        head = head->next;
    }
    return subject_head;
}

// Edit an the subject and the body of an email using its id it existed and return the head
// Return NULL otherwise
inbox* edit_by_id(inbox *head, int id, char subject[32], char body[256]) {
    if(is_empty(head)) return NULL;
    if(id > Id + 1) return NULL;
    if(id <= 0) return NULL;
    bool exist_id = false;
    inbox *temp = head;
    while(temp != NULL) {
        if(id == temp->email.id) exist_id = !exist_id;
        temp = temp->next;
    }
    if(!exist_id) return NULL;
    temp = head;
    while(temp->email.id != id) {
        temp = temp->next;
    }
    memset(temp->email.subject, 0, 32);
    memset(temp->email.body, 0, 256);
    strcpy(temp->email.subject, subject);
    strcpy(temp->email.body, body);
    return head;
}

// Change the read status of an email using its id
inbox* mark_read_by_id(inbox *head, int id) {
    if(is_empty(head)) return NULL;
    if(id > Id + 1) return NULL;
    if(id <= 0) return NULL;
    bool exist_id = false;
    inbox *temp = head;
    while(temp != NULL) {
        if(id == temp->email.id) exist_id = !exist_id;
        temp = temp->next;
    }
    if(!exist_id) return NULL;
    temp = head;
    while(temp->email.id != id) {
        temp = temp->next;
    }
    temp->email.r_status = !temp->email.r_status;
    return head;
}
