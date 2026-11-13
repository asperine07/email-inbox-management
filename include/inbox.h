#ifndef INBOX_H
#define INBOX_H

/* ========================================================
 * MEMBER A: Foundation & Memory Management (foundation.c)
 * ======================================================== */
#include<stdlib.h>
#include<stdio.h>
#include<stdbool.h>
#include<string.h>

typedef struct date {
    int year;
    int month;
    int day;
} date;

// The structure of email //
typedef struct email {
    int id;
    char s_name[32];
    char subject[32];
    char body[256];
    struct date r_date;
    bool r_status; // r_status==true the email was read , else the email unread //
    struct email *next;
} email;

bool isEmpty(email *p); // check if the list is empty if it's empty it return true else return false //
void displayAll(email *p); //display all the list and print info //


/* ========================================================
 * MEMBER B: Insertion & Deletion (insertion.c)
 * ======================================================== */
#include <time.h>   
extern int Id;
void addMessage(email **head, email **tail);
/* ========================================================
 * MEMBER C: Search, Modification & UI (search.c)
 * ======================================================== */


/* ========================================================
 * MEMBER D: Sorting (sort.c)
 * ======================================================== */

#endif // INBOX_H
