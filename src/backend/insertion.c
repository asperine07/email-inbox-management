#include "inbox.h"
/*
 * Insertion & Deletion (insertion.c)
 */

// Inisialize the Id
int Id = 1;

// Create an empty list.
inbox* create_empty_list(inbox *head) {
    head = NULL;  
    return head;
}

// Get the head of a new full node
// insertion at the head
inbox* add_message(inbox *head, Email email) {
    inbox *new;
    new = (inbox*)malloc(sizeof(inbox));
    if(new == NULL) return NULL;
    new->email = email;
    new->email.id = Id;
    new->email.r_status = false;
    new->next = head;
    head = new;
    Id++;
    return head;
}

// Add a node at the end or create one if it doesn't exist
inbox* insert_at_end(inbox *head, Email email) {
    if(is_empty(head)) return add_message(head, email);
    inbox *new, *temp;
    new = (inbox*)malloc(sizeof(inbox));
    if(new == NULL) return NULL;
    temp = head;
    while(temp->next != NULL) {
        temp = temp->next;
    }
    new->email = email;
    new->email.id = Id;
    new->email.r_status = false;
    temp->next = new;
    new->next = NULL;
    Id++;
    return head; 
}

// Insert at position using the identifier(id), 1 before/ 0 after it using flag.
// Return NULL if id doesn't exist or memory allocation failed
inbox* insert_at_id(inbox *head, Email email, int id, int flag) {
    if(is_empty(head)) return add_message(head, email);
    if(head->email.id == id && flag == 1) return add_message(head, email);
    if(head->email.id == id && flag == 0 && head->next == NULL) return insert_at_end(head, email);
    if(id > Id - 1) return NULL;
    if(id <= 0 ) return NULL;
    bool exist_id = false;
    inbox *temp = head;
    while(temp != NULL) {
        if(id == temp->email.id) exist_id = !exist_id;
        temp = temp->next;
    }
    if(!exist_id) return NULL;

    inbox *new;
    new = (inbox*)malloc(sizeof(inbox));
    if(new == NULL) return NULL;
    temp = head;
    new->email = email;
    new->email.id = Id;
    new->email.r_status = false;
    while(temp->email.id != id && temp->next->email.id != id) {
        temp = temp->next;
    }
    if (flag == 1) {
        new->next = temp->next;
        temp->next = new;
    } else {
        if(temp != head) temp = temp->next;
        new->next = temp->next;
        temp->next = new;
    }

    Id++;
    return head;
}

// Delete the first email or return null if it doesn't exist
inbox* delete_at_head(inbox *head) {
    if(is_empty(head)) return NULL;
    inbox *temp = head;
    head = head->next;
    free(temp);
    temp = NULL;
    return head;
}

// Delete the last node and return the new head.
// Return null if it doesn't exist
inbox* delete_at_end(inbox *head) {
    if(is_empty(head)) return NULL;
    if(head->next == NULL) return delete_at_head(head);
    inbox *temp, *prev;
    temp = head;
    while(temp->next != NULL) {
        prev = temp;
        temp = temp->next;
    }
    prev->next = NULL;
    free(temp);
    temp = NULL;
    return head;
}

// Delete an email using its id or return null if the head is null or the id doesn't exist
inbox* delete_at_id(inbox *head, int id) {
    
    if(is_empty(head)) return NULL;
    if(id > Id - 1) return NULL;
    if(id <= 0) return NULL;
    bool exist_id = false;
    inbox *temp = head;
    if(head->email.id == id) return delete_at_head(head);
    while(temp != NULL) {
        if(id == temp->email.id) exist_id = !exist_id;
        temp = temp->next;
    }
    if(!exist_id) return NULL;

    inbox *prev;
    temp = head;
    while(temp->email.id != id) {
        prev = temp;
        temp = temp->next;
    }    
    prev->next = temp->next;
    free(temp);
    temp = NULL;
    return head;   
}
