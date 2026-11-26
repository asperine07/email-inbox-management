#include "inbox.h"

// Initialize that variable
inbox *stack_head = NULL;
int rm = 0;
// Push to the stack
void push(inbox *current_head) {
    if(stack_head != NULL && stack_head->email.id == current_head->email.id) return;
    inbox *new;
    new = (inbox*)malloc(sizeof(inbox));
    if(new == NULL) return;
    new->email = current_head->email;
    new->next = stack_head;
    stack_head = new;
    rm = 0;
}

// Pop from the stack
inbox* pop() {
    if(stack_head == NULL) return NULL;
    inbox *temp = stack_head;
    if(rm != 0) {
        stack_head = stack_head->next;
        free(temp);
        temp = NULL;
    }
    rm++;
    return stack_head;
}
//clear stack when the use call the push func only
void free_all() {
    free_memory(&stack_head);
}

// Add a case using head
// The ref_pointer to decide where you will Add
// The flag to decide if above or below (1 means up / 0 means down)
void add_case(test_case **head_cases, test_case *ref_pointer, char test_case_name[32], int flag) {
    test_case *new;
    head_pack *new_one;
    new = (test_case*)malloc(sizeof(test_case));
    new_one = (head_pack*)malloc(sizeof(head_pack));
    if(new == NULL) return;
    strcpy(new->test_case_name, test_case_name);
    new_one->main_head = NULL;
    new_one->total_emails = 0;
    new->cases = new_one;
    new->next = NULL;
    if(*head_cases == NULL) {
        *head_cases = new;
    } else {
        if(*head_cases == ref_pointer) {
            if(flag == 1) {
                new->next = *head_cases;
                *head_cases = new;
            } else {
                new->next = (*head_cases)->next;
                (*head_cases)->next = new; 
            }
            return;
        }
        test_case *temp = *head_cases;
        while(temp->next != ref_pointer) {
            temp = temp->next;    
        }
        if(flag == 1) {
            new->next = temp->next;
            temp->next = new;
        } else {
            temp = temp->next;
            new->next = temp->next;
            temp->next = new;
        }
    }
}

// Delete a cases using it's ref_pointer
void delete_case(test_case **head_cases, test_case *ref_pointer) {
    if(*head_cases == ref_pointer) {
        *head_cases = (*head_cases)->next;
        free(ref_pointer);
        return;
    } 
    test_case *prev, *temp;
    temp = *head_cases;
    while(temp != ref_pointer) {
        prev = temp;
        temp = temp->next;
    }
    prev->next = temp->next;
    free(temp);
    temp = NULL;
}

// Free all cases node from memory when you exit from program
void free_all_case(test_case **head_cases) {
    test_case *temp;
    while(*head_cases != NULL) {
        temp = *head_cases;
        *head_cases = (*head_cases)->next;
        free(temp);
    }
}
