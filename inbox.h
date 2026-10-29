#ifndef INBOX_H
#define INBOX_H

#define MAX_SENDER_LEN 64
#define MAX_SUBJECT_LEN 128
#define DATE_LEN 11 // YYYY-MM-DD + null terminator

typedef enum {
    UNREAD = 0,
    READ = 1
} ReadStatus;

// Message Node definition
typedef struct Message {
    int id;
    char sender[MAX_SENDER_LEN];
    char subject[MAX_SUBJECT_LEN];
    char date[DATE_LEN];
    ReadStatus read_status;
    struct Message *next;
} Message;

// Singly Linked List container
typedef struct List {
    Message *head;
} List;

// Global next available ID counter (managed in insertion.c)
extern int nextId;

/* ========================================================
 * MEMBER A: Foundation & Memory Management (foundation.c)
 * ======================================================== */
List* createList(void);
int isEmpty(const List *list);
void displayAll(const List *list);
void displayUnread(const List *list);
int countMessages(const List *list);
int countUnread(const List *list);
void freeMemory(List *list);

/* ========================================================
 * MEMBER B: Insertion & Deletion (insertion.c)
 * ======================================================== */
void addMessage(List *list);
void insertAtEnd(List *list);
void insertAtPosition(List *list, int position);
void deleteMessage(List *list);

/* ========================================================
 * MEMBER C: Search, Modification & UI (search.c)
 * ======================================================== */
void searchBySender(const List *list);
void searchBySubject(const List *list);
void markAsRead(List *list);
void modifyMessage(List *list);
void mainMenu(List *list);

/* ========================================================
 * MEMBER D: Sorting (sort.c)
 * ======================================================== */
void sortByDateAsc(List *list);
void sortByDateDesc(List *list);
void sortByDate(List *list);

#endif // INBOX_H
