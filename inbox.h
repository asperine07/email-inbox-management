#ifndef INBOX_H
#define INBOX_H

/* ========================================================
 * MEMBER A: Foundation & Memory Management (foundation.c)
 * ======================================================== */
 typedef struct date {
 int year,month,day;
}date;
// the email struct//
typedef struct email {
 int id;
 char s_name[32];
 char subject[32];
 char body[256];
 struct date r_date;
 bool r_status;// (r_status==true) the email was read , if (r_status==false) the email unread //
 struct email *next;
}email;
isEmpty(email *p);// check if the list is empty if it's empty it return true else return false //
displayAll(email *p).//display all the list and print info //
/* ========================================================
 * MEMBER B: Insertion & Deletion (insertion.c)
 * ======================================================== */


/* ========================================================
 * MEMBER C: Search, Modification & UI (search.c)
 * ======================================================== */


/* ========================================================
 * MEMBER D: Sorting (sort.c)
 * ======================================================== */

#enddef // INBOX_H
