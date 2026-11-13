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
typedef struct Email {

    int id;
    char s_name[32];
    char subject[32];
    char body[256];
    struct date r_date;
    bool r_status; // r_status==true the email was read , else the email unr  ead //
} Email;

typedef struct inbox {
    Email email;
    struct inbox *next;
} inbox;


/* ========================================================
 * MEMBER B: Insertion & Deletion (insertion.c)
 * ======================================================== */
#include <time.h>   
extern int Id;

/* ========================================================
 * MEMBER C: Search, Modification & UI (search.c)
 * ======================================================== */


/* ========================================================
 * MEMBER D: Sorting (sort.c)
 * ======================================================== */

#endif // INBOX_H
