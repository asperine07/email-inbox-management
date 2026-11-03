#include "inbox.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>

/*
 * Member A: Foundation & Memory Management
 */

// Check if the list is empty //
bool isEmpty(email *p){
    if(p == NULL) {
        return true ;
    } else {
        return false ;
    }
}

// display all the list
void displayAll(email *p){
    email *temp;
    char read[8];
    int i = 0;
    if(p == NULL){
        printf(" The list is empty \n");
        return;
    }
    temp = p;

    while(temp != NULL){
        i++;
	    if(temp->r_status == true){
		    strcpy(read,"Read");
	    } else {
		    strcpy(read,"Unread");
	    }
	    printf("the %d email \n",i);
	    printf("ID: %d || sender: %s || subject: %s || date : %d-%d-%d || read status: %s \n",temp->id, temp->s_name, temp->subject, temp->r_date.year ,temp->r_date.month, temp->r_date.day, read);
	    printf("The body is : \n");
	    printf("%s \n",temp->body);
	    temp = temp->next;
    }
}
