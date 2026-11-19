#include "inbox.h"

//Initialize that variable
inbox *stack_head = NULL;

// Push to the stack
void push(inbox *current_head) {
    inbox *temp;
    temp = (inbox*)malloc(sizeof(inbox));
    if(temp == NULL) return;
    temp->email = current_head->email;
    temp->next = stack_head;
    stack_head = temp;
}

//clear stack when the use call the push func only
void free_all() {
    free_memory(&stack_head);
}

// Create test cases using FIFO method (the head will be fixed)
// Here you need to pass new head each time (or null to create a new cases)
// If the head is null you need to create messages and implement your email manual
// Each case has a name and pointed to a head of a random user emails messages
void create_new_case(test_case **t_cases, char case_name[32], inbox *head) {
    test_case *new;
    static test_case *temp;
    new = (test_case*)malloc(sizeof(test_case));
    if(new == NULL) return;
    new->test_case_name = case_name;
    new->cases = head;
    new->next = NULL;
    if(*t_cases == NULL) {
        *t_cases = new;
        temp = new;
    } else {
        temp->next = new;
        temp = new;
    }
}
