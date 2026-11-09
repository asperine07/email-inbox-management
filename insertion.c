#include <stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include "inbox.h"

void addMessage(email*head){
    bool b=isEmpty(*head);
  if(b==1){
    email*temp=malloc(sizeof(email));
    temp->next=head;
head=temp;
temp=NULL;
   }
}

void insertAtEnd(email*head){
  
  bool b=isEmpty(*head);
  if(b==1){
email*temp=malloc(sizeof(email));
email*p;
p=head;
while (p->next!=NULL)
{
    p=p->next;
}
temp=p;
temp=NULL;
p=NULL;
 }   
}

void insertAtPositoin(email*head,int i){
       bool b=isEmpty(*head);
  if(b==1){
    email*temp=malloc(sizeof(email));
    email*p;
    email*c;
    p=head;
    c=head->next;
    for (int j = 0; j < i; j++)
    {
        p=p->next;

        c=c->next;
    }
    p->next=temp;
    temp->next=c;
    c=NULL;
    p=NULL;
    temp=NULL;
   }
}

void deletmessage(email*head,int i){ //put 0 if you want to delet in the beginning
     bool b=isEmpty(*head);
  if(b==1){
  email*temp;
temp=head;
 if(i==0){
   head=head->next;
   free(temp);
   temp=NULL;
 }
 else{
  email *c;
  for (int j = 0; j < i; j++)
  {
    c=temp;
    temp=temp->next;
  }

  if (temp->next==NULL)
  {

   free(temp); // delet in the end
   temp=NULL;
  }
    
  else{
   c->next=temp->next;
   free(temp);
   c=NULL;
   temp=NULL;
   }
 }  
 }      
}
