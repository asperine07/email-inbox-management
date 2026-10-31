#include "inbox.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
// the date struct //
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
 bool r_status;//if (r_status==true) the email was read , if (r_status==false) the email unread //
 struct email *next;
}email;
// check if the list is empty //
bool isEmpty(email *p){
if(p==NULL){
return true ;
}else{
return false ;
}
}
// display all the list //
void displayAll(email *p){
email *j;
char read[10];
int i=0;
if(p==NULL){
    printf(" the list is empty \n");
    return;
}
j=p;

while(j!=NULL){
        i++;
if(j->r_status==true){
strcpy(read,"read");
}else{
strcpy(read,"no-read");
}
printf("the %d email \n",i);
printf("ID: %d || sender: %s || subject: %s || date : %d-%d-%d || read status: %s \n",j->id,j->s_name,j->subject,j->r_date.day,j->r_date.month,j->r_date.year,read);
printf("The body is : \n");
printf("%s \n",j->body);
j=j->next;
}
}
/*
 * Member A: Foundation & Memory Management
 */
