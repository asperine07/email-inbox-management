#ifndef INBOX_H
#define INBOX_H

// Necessary libraries for that structure
#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>
#include<string.h>

// General structure of node
typedef struct date {            
    int year;                    
    int month;                   
    int day;                     
} date;             

// Email structure
typedef struct Email {           
    int id;
    char s_name[32];
    char subject[32];
    char body[256];
    struct date r_date;
    bool r_status; //true means email is readed, false means unreaded 
} Email;

// The node structure
typedef struct inbox {
    Email email;
    struct inbox *next;
} inbox;

// Frontend suggestion
typedef struct head_pack {
    int total_emails;
    inbox *main_head;
} head_pack;

// Test case node
typedef struct test_case {
    char test_case_name[32];
    head_pack *cases;
    struct test_case *next;
} test_case;

/* ========================================================
 * MEMBER A: Foundation & Memory Management (foundation.c)
 * ======================================================== */

//Create an emapty list (I really don't why this function exist but I saw it as a req in common specification)
inbox* create_empty_list(inbox *head);

// You get true (is empty) or false (ins't)
bool is_empty(inbox *head);

// This function return a head of unread's list so you should create
// a varaible (Attention: don't put the returned value at the original head).
// The when you done with it call free_memory function and pass the created 
// varaible in it to remove it and free heap
inbox* unread_messages(inbox *head);

int count_messages(inbox *head);
int count_unread(inbox *head);

// Here you should pass the variable by address using & e.g: free_memory(&head).
// To free all nodes
void free_memory(inbox **head);

/* ========================================================
 * MEMBER B: Insertion & Deletion (insertion.c)
 * ======================================================== */

// Use extern to increase it from multi files
extern int Id;

// Create now email at the head of the list and returned the new head
// Return NULL if allocation failed
inbox* add_message(inbox *head, Email email);

// Add a new email at the end or create one if the head is NULL
// Return NULL if allocation failed
inbox* insert_at_end(inbox *head, Email email);

// Insert at position using the identifier(id)
// Flag is 0 means before and 1 means after
// Return head when success
// Return NULL if: head is null or id doesn't exist or memory allocation fai  led
inbox* insert_at_id(inbox *head, Email email, int id, int flag);

// Delete the first email and return the new head.
// Return if the list is empty
inbox* delete_at_head(inbox *head);

// Delete the last node and return head when seccuss
// Return null if it doesn't exist
inbox* delete_at_end(inbox *head);

// Delete an email using its id and return head when success
// Return null is the head is null or the id doesn't exist
inbox* delete_at_id(inbox *head, int id);

/* ========================================================
 * MEMBER C: Search, Modification (search.c)
 * ======================================================== */

// Create the list of emails was sending by the same sender and return the h  ead of it.
// Should free that new head after using it by free_memory(&new_head)
inbox* search_by_sender(inbox *head, char sender_name[32]);

// Create the list of emails of smae subjects and return the head of it.
// Should free that new head using free_memory(&new_head)
inbox* search_by_subject(inbox *head, char subject[32]);

// Edit an the subject and the body of an email using its id it existed and   return the head
// Return NULL otherwise.
inbox* edit_by_id(inbox *head, int id, char subject[32], char body[256]);

// Change the read status of an email using its id
inbox* mark_read_by_id(inbox *head, int id);

/* ========================================================
 * MEMBER D: Sorting (sort.c)
 * ======================================================== */

#include <stdint.h>

// Sort the emails from oldest to newest
// Return the head of a sorted list
inbox* sort_by_date_asc(inbox *head);

// Sort the emails from newest to oldest
// Return the head of a sorted list
inbox* sort_by_date_desc(inbox* head);

/*===========================================================
 * MEMBER backend: create test cases to frontend (history.c)  
 *=========================================================== */

// Stack head to use it in many places in history.c
extern inbox *stack_head;

// Remove varaible to decide when pop the stack
extern int rm;

// Push to the stack 
void push(inbox *current_head);

// Pop from the stack and remove auto.
// Berofe closing the program you should call free_all() to free the stack 
inbox* pop();

// Add a case using head
// The ref_pointer to decide where you will Add
// The flag to decide if above or below (1 means up / 0 means down)
void add_case(test_case **head_cases, test_case *ref_pointer, char test_case_name[32], int flag);

// Delete a cases using it's ref_pointer
void delete_case(test_case **head_cases, test_case *ref_pointer);

// Free the stack by calling this function when you call push only without poping
void free_all();

// Free all cases node from memory when you exit from program
void free_all_case(test_case **head_cases);

#endif // INBOX_H
