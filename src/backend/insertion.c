#include "inbox.h"
int Id = 1;

// Add a message (Insert at beginning) using LIFO method
// pass the head by address
void addMessage(email **head, email **tail) {
    char sender[32];
    char subject[32];
    char body[256];
    time_t now = time(NULL);
    struct tm *t =localtime(&now); 
    email *new;
    new = (email*)malloc(sizeof(email));
    if(new == NULL) {
        printf("Allocation Error...");
        return;
    }
    printf("Please type the sender's name...");
    fgets(sender, sizeof(sender), stdin);
    sender[strcspn(sender, "\n")] = '\0';
    
    printf("Please type the subject...");
    fgets(subject, sizeof(subject), stdin);
    subject[strcspn(subject, "\n")] = '\0';
    
    printf("Please type the content of mail...");
    fgets(body, sizeof(body), stdin);
    body[strcspn(body, "\n")] = '\0';
    
    new->id = Id;
    strcpy(new->s_name, sender);
    strcpy(new->subject, subject);
    strcpy(new->body, body);
    new->r_date.year = t->tm_year + 1900;
    new->r_date.month = t->tm_mon + 1;
    new->r_date.day = t->tm_mday;
    new->r_status = true;
    new->next = NULL;
    if(*head == NULL) {
        *head = *tail = new;
    } else {
    new->next = *head;
    *head = new;
    }
    Id++;
}
