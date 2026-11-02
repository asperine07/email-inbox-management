#include "inbox.h"

void serch_by_sender(email *head){
    email *temp;
    int i=0;
    char who[32];
    temp=head;
     printf("please type the  sender...\n");
    fgets(who, sizeof who,stdin);
    who[strcspn(who,"\n")]='\0';
    
while (temp!=NULL){
   if (strcmp(temp->s_name, who) == 0){
        i++;
        printf("the %d email \n",i);
	    printf("ID: %d || sender: %s || subject: %s || date : %d-%d-%d || read status: %s \n",temp->id, temp->s_name, temp->subject, temp->r_date.year ,temp->r_date.month, temp->r_date.day, temp->r_status);
	    printf("The body is : \n");
	    printf("%s \n",temp->body);
	    
        
    }
    temp = temp->next;
    }
    printf("\n%d matches\n",i);


}
void serch_by_subject(email *head){
    email *temp;
    char temp_sub[32];
    int i=0;
    temp=head;
    printf("please type the  subject...\n");
    fgets(temp_sub, sizeof temp_sub,stdin);
    temp_sub[strcspn(temp_sub,"\n")]='\0';
    
while (temp!=NULL){
    if (strcmp(temp->subject, temp_sub) == 0){
        i++;;
        printf("the %d email \n",i);
	    printf("ID: %d || sender: %s || subject: %s || date : %d-%d-%d || read status: %s \n",temp->id, temp->s_name, temp->subject, temp->r_date.year ,temp->r_date.month, temp->r_date.day,temp->r_status);
	    printf("The body is : \n");
	    printf("%s \n",temp->body);

        
    } 
     temp = temp->next;
    }
     printf("\n%d matches\n",i);

}

void edit_by_id(email *head,int ID){
    email *temp;
    temp=head;
    char temp_sub[32];
    char temp_body[256];
    int n;
    while (temp!=NULL){
            if (temp->id==ID){
                    printf("please type the new sunject...\n");
                    fgets(temp_sub, sizeof temp_sub,stdin);
                    temp_sub[strcspn(temp_sub,"\n")]='\0';
                    strcpy(temp->subject,temp_sub);
                    printf("plrase type the new email body...\n");
                    n=fread(temp_body,1,sizeof temp_body-1,stdin);
                    temp_body[n]='\0';
                    strcpy(temp->body,temp_body);
                    return;
                
            }
            temp=temp->next;
            }
            printf("match not found\n");

}
void read_by_id(email *head,int ID){
    email *temp;
    temp=head;
     while (temp!=NULL){
            if (temp->id==ID){
                    temp->r_status=true;
                    return;
            }
            temp=temp->next;
     }
      printf("match not found\n");
}
