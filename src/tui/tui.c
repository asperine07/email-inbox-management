#include <ncurses.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "inbox.h"
  


typedef struct stack_node {
    test_case *tc;
    struct stack_node *next;
}stack_node;
typedef struct stack_node_email {
    inbox *tc;
    struct stack_node_email *next;
}stack_node_email;

static stack_node *stack_top = NULL;
int total_case = 0; 
int select=1;
test_case *latest;
test_case *first_0;
test_case *head_test;


static stack_node_email *stack_top_email = NULL;

int *phase;
int flag_serch=0;
int pos;
int select_2=1;
 int total_steps=1;
 int total_steps_2=1;

inbox *first;
inbox *first_2;
inbox *latest_2;
inbox *passed;
head_pack *main_head_phase;
head_pack *serch_head_phase;






test_case *pop(void) {

    if (stack_top == NULL)
        return NULL;

    stack_node *temp = stack_top;

    test_case *t = temp->tc;

    stack_top = stack_top->next;

    free(temp);

    return t;
}

void puch(test_case *t) {                 /* push */
    stack_node *n = malloc(sizeof(stack_node));
    if (!n) return;
    n->tc = t;
    n->next = stack_top;
    stack_top = n;
}



void free_stack(void) {
    while (stack_top) {
        stack_node *n = stack_top;
        stack_top = n->next;
        free(n);
    }
}

/* Create a new test case */


static test_case *new_case(const char *name) {
    test_case *n = malloc(sizeof(test_case));
    if (!n) return NULL;

    n->cases = malloc(sizeof(head_pack));
    if (!n->cases) {
        free(n);
        return NULL;
    }
    n->cases->main_head = NULL;
    n->cases->total_emails = 0;

    strncpy(n->test_case_name, name, 31);
    n->test_case_name[31] = '\0';
    n->next = NULL;
    return n;
}

/* Insert at the beginning */
void add_case_head_(test_case **head, const char *name) {
    if (!head) return;

    test_case *n = new_case(name);
    if (!n) return;

    n->next = *head;
    *head = n;
    total_case++;                 /* only count on success */
}

/* pos: 1 = above ref, 0 = below ref */
void add_case_(test_case **head, const char *name, test_case *ref, int pos) {
    if (!head) return;

    if (*head == NULL || ref == NULL) {
        add_case_head_(head, name);
        return;
    }

    if (pos == 1 && ref == *head) {      /* above the head = new head */
        add_case_head_(head, name);
        return;
    }

    test_case *n = new_case(name);
    if (!n) return;

    if (pos == 0) {                      /* below */
        n->next = ref->next;
        ref->next = n;
    } else {                             /* above */
        test_case *p = *head;
        while (p && p->next != ref)
            p = p->next;

        if (!p) {                        /* ref not in list */
            free(n->cases);
            free(n);
            return;
        }
        n->next = ref;
        p->next = n;
    }
    total_case++;
}

/* Delete a test case */
void deleat_case_(test_case **head, test_case *ref) {
    if (!head || !*head || !ref) return;

    /* unlink */
    if (*head == ref) {
        *head = ref->next;
    } else {
        test_case *p = *head;
        while (p && p->next != ref)
            p = p->next;
        if (!p) return;                  /* not found: free nothing */
        p->next = ref->next;
    }

    /* free the emails, then the pack, then the case */
    if (ref->cases) {
        inbox *c = ref->cases->main_head;
        while (c) {
            inbox *tmp = c;
            c = c->next;
            free(tmp);
        }
        free(ref->cases);
    }
    free(ref);
    total_case--;
}

#define add_case_head(h, n)       add_case_head_(&(h), (n))
#define add_case(h, n, ref, pos)  add_case_(&(h), (n), (ref), (pos))
#define deleat_case(h, ref)       deleat_case_(&(h), (ref))


 void read_TUI(WINDOW *scr, char* buf,int size,int x, int y,int *flag_add ){
		
        *flag_add=0;

        buf[0]='\0';
        int key;
        int len=0;
        wmove(scr,x,y);
        while (1){
            key=wgetch(scr);
            if (key==4){break;}
            if ((key == KEY_BACKSPACE || key == 8 || key == 127 ) && len!=0){
                buf[len-1]='\0';

				wmove(scr,x,y);
				wclrtoeol(scr);
    	    	wprintw(scr,"%s",buf);
            	len-=1;


            }else if(key=='\n'){
				*flag_add=1;
				
				return;
			}else if(key==27){
				*flag_add=0;
				
				return;
		

			}else if(len<size-1 && key!=KEY_BACKSPACE && key!=8 && key!=127){

	
                buf[len]=key;
				buf[len+1]='\0';
                len+=1;

                wmove(scr,x,y);
				wclrtoeol(scr);
                wprintw(scr,"%s",buf);

           }
		}
	
}

void init_see(test_case *p, test_case **screen){
	int i=0;
	test_case *q;
	q=p;
	while(q!=NULL && i<10){
	screen[i]=q;
	q=q->next;
	i+=1;
	}
	if(i!=0){
            latest=screen[i-1];

	}
	while (i<10){
	screen[i]=NULL;
	i++;
	}
	return;
	}

void in_name_case(WINDOW *leg,char *c_name,int *flag){
    werase(leg);
    curs_set(1);
    int x,y;
    wattron(leg,COLOR_PAIR(2));
    mvwprintw(leg,2,COLS/5,"please inter the name of the new case:");
    wattroff(leg,COLOR_PAIR(2));
    getyx(leg,x,y);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,10,COLS/2-30,"inter to conferm");
    mvwprintw(leg,10,COLS/2+25,"ESC:exit");
    wattroff(leg,COLOR_PAIR(5));
    read_TUI(leg,c_name,32,x,y+1,flag);
    curs_set(0);




}
void ar_fill(int *T,int n, int x, int y){
    int c=0;
    while (c<n){
        if (c>=x || c<=y){
            T[c]=1;
	    c+=1;
        }else{
            T[c]=0;
	    c+=1;
        }
    }
    return;

}
void bar(int *bar,int t_list,int t_steps,int n){
    int lower_bound;
    int upper_bound;
    int c;
    if(t_list<=10){
        ar_fill(bar,n,0,n-1);
    }else{
        int leep=fmax(1,t_list-10);
        int jump=fmax(1,t_steps-10);

        lower_bound=floor((n/(float)leep)*(jump-1));
        upper_bound=ceil((n/(float)leep)*(jump));
        ar_fill(bar,n,lower_bound,upper_bound);
        return;

    }


}

void del_win(WINDOW *scr,int x, int y,int n){
	int c=1;
	while(c<=n){
		mvwaddch(scr,x,y+c-1,' '|A_NORMAL);
		c+=1;
	}
return;
	
	
}






void print_leg_test(WINDOW *leg){
    werase(leg);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,2,COLS/2-32,"D:deleat");
    mvwprintw(leg,2,COLS/2+20,"A:add");
    mvwprintw(leg,6,COLS/2-5,"ESC:exit");
    wattroff(leg,COLOR_PAIR(5));
    return;


}
void print_empty(WINDOW *leg){
    werase(leg);

    wattron(leg,COLOR_PAIR(6));
    mvwprintw(leg,2,COLS/5,"no test case avalable please add one by pressing A");
    mvwprintw(leg,6,COLS/2-5,"ESC:exit");

    wattroff(leg,COLOR_PAIR(6));
      return;


}
int up_or_down(WINDOW *leg){
	keypad(leg, TRUE);
    while(1){
        int key=wgetch(leg);
        if (key==KEY_UP){
            return 1;
        }else if(key==KEY_DOWN){
            return 0;
        }
	
    }


}
void up_down(WINDOW *leg){
    werase(leg);
    wattron(leg,COLOR_PAIR(5));

    mvwprintw(leg,2,COLS/2-30,"please chose if it will be added above selection or bellow");
    mvwprintw(leg,6,COLS/2-14,"UP_ARROW");
    mvwprintw(leg,6,COLS/2+6,"DOWN_ARROW");
    wattroff(leg,COLOR_PAIR(5));
    return;
}



void shift_down(test_case **screen,test_case *neww){

	int i=0;
	while (i>=0){
	screen[i+1]=screen[i];
	i-=1;
	}
	screen[0]=neww;
	return;
	}
void shift_up(test_case **screen,test_case *neww){
    puch(screen[0]);                                     //backend
	int i=1;
	while (i<=8){
	screen[i-1]=screen[i];
	i+=1;
	}
	screen[9]=neww;
	return;
	}


void fill_window(test_case **screen,WINDOW *scr,int select,int *position){
	
	int COLLS= getmaxx(scr);
	int i;
	mvwhline(scr,2,1,ACS_HLINE,COLLS-2);

	for ( i=2;i<=10;i++){

	mvwhline(scr,i*2,1,ACS_HLINE,COLLS-4);

	}
	mvwvline(scr,3,COLLS-3,ACS_VLINE,19);
	wbkgd(scr,COLOR_PAIR(3));


	wattron(scr,COLOR_PAIR(4));
	mvwprintw(scr,1,2,"folder name:");
	wattroff(scr,COLOR_PAIR(4));

	 i=1;
	while(i<=10 && screen[i-1]!=NULL){
	if ( select==i){
    del_win(scr,i*2+1,2,COLLS-5);
	mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->test_case_name);
	mvwchgat(scr,i*2+1,2,COLLS-6,A_NORMAL,4,NULL);
	}else{
	del_win(scr,i*2+1,2,COLLS-5);
	mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->test_case_name);

	}
	i+=1;
	}
	while(i<=10){
	del_win(scr,i*2+1,2,COLLS-4);
	mvwprintw(scr,i*2+1,2,"-");

	i+=1;

	}
	i=0;
	while(i<=18 ){
	if (position[i]==1){
	mvwaddch(scr,i+3,COLLS-2,' '| A_REVERSE);

	}else{
		mvwaddch(scr,i+3,COLLS-2,' '| A_NORMAL);
	}
	i+=1;
	}
	wrefresh(scr);
	return;
}

    void test_case_meneu( int *phase){
    total_steps=1;
    test_case *temp;
    char buff[32];
    int *flag_add;
    
    int s_bar[19];
    test_case *see_now[10];
    test_case *test;
    
    test=head_test;
   
    WINDOW *scroll =newwin(23,COLS*3/5,13,COLS/5);
    WINDOW *legend =newwin(23,COLS,40,0);
    bkgd(COLOR_PAIR(1));
    wbkgd(legend,COLOR_PAIR(2));
    box(scroll,0,0);
    int i;
    attron(COLOR_PAIR(1));

mvprintw(0,COLS/2-20,"____ __  __   _   ___ _     ____  ");
mvprintw(1,COLS/2-20,"|____|  \\/  | / \\ |_ _| |   / ___| ");
mvprintw(2,COLS/2-20,"| _| | |\\/| |/ _ \\ | || |   \\___ \\ ");
mvprintw(3,COLS/2-20," |___| |  | / ___ \\| || |___ ___) |");
mvprintw(4,COLS/2-20,"|____|_|  |/_/   \\_\\___|_____|____/");
	attroff(COLOR_PAIR(1));
	attron(COLOR_PAIR(2));
	mvprintw(4,1,"Gacem , Mohamed Zkaria , Group 4, 252531727419");
        mvprintw(4,COLS-47,"Nechem , Abderrahmane , Group 4, 252531797017");
        mvprintw(6,1,"Benkhaled ,  Ali , Group 4, 252531295411");
        mvprintw(6,COLS-47,"Meddah, Yacine , Group 4, 25253170002");

	mvhline(8,0,ACS_HLINE,COLS);
       	attroff(COLOR_PAIR(2));
	flag_add = malloc(sizeof(int));
        refresh();
        //init_see(head_test,see_now);


    while(1){
	 init_see(first_0,see_now);
	 bar(s_bar,total_case,total_steps,19);
     fill_window(see_now,scroll,select,s_bar);
	 print_leg_test(legend);
	 wrefresh(legend);
	 


        while (latest==NULL){
				print_empty(legend);
                wrefresh(legend);
                int key= getch();
		print_empty(legend);
                wrefresh(legend);
                if (key=='a'||key=='A'){
                        in_name_case(legend,buff,flag_add);
                        if (*flag_add==0){
                            continue;
                        }else{
							mvprintw(0,0,"hello");

                            add_case_head(head_test,buff);//backend
                           
			    
							mvprintw(30, 0, "HEAD: %p", (void*)head_test);
							mvprintw(31, 0, "NAME: %s", head_test->test_case_name);
							first_0=head_test;
							init_see(head_test, see_now);
							if(latest==NULL){
							mvprintw(32, 0, "SCREEN[0]: %p", (void*)see_now[0]);
							mvprintw(33, 0, "SCREEN NAME: %s", see_now[0]->test_case_name);}

							refresh();


                        }

                }else if(key==27){
		*phase=0;
		return;
	}

        }
     fill_window(see_now,scroll,select,s_bar);
     refresh();
     print_leg_test(legend);
     wrefresh(legend);



       	int key = getch();
	if (key==KEY_UP){
            print_leg_test(legend);
            wrefresh(legend);
			temp=pop(); //backend
			if(temp){
				if (select==1){

				//shift_down(see_now,temp);
				//latest=see_now[9];
				first_0=temp;
				total_steps+=1;
				}else{
				    select-=1;
				    total_steps-=1;
				}
			}else if(see_now[0]!=see_now[select-1]){
				 select-=1;
                 total_steps-=1;
			}
	}else if(key==KEY_DOWN){
            wrefresh(legend);
			if(latest->next){
				if(select==10){
				//shift_up(see_now,latest->next);
				//latest = latest->next;
				puch(first_0);
				first_0=first_0->next;
				total_steps+=1;

			        }else{
			            select+=1;
                        total_steps+=1;
			        }
					
			}else if(latest!=see_now[select-1]){
				 select+=1;
                 total_steps+=1;
			}
				
        }else if(key==27){
			*phase=0;
			free_stack(); //backend
			 return;
        }else if(key=='\n'){
			main_head_phase=see_now[select-1]->cases;
			*phase=2;
			return;
	} else if(key=='a'||key=='A'){
	        up_down(legend);
                wrefresh(legend);
                int pos=up_or_down(legend);
                in_name_case(legend,buff,flag_add);
		wrefresh(legend);
                add_case(head_test,buff,see_now[select-1],pos);
                init_see(see_now[0],see_now);

	} else if(key=='d'||key=='D'){
			    deleat_case(head_test,see_now[select-1]); //backend
			    select=1;
			    total_steps=1;
			    init_see(head_test,see_now); //sorry other way is complicatted
			    free_stack();
			    continue;
			    






        refresh();



    	    }



        }
    }










inbox *pop_email(void) {

    if (stack_top_email == NULL)
        return NULL;

    stack_node_email *temp = stack_top_email;

    inbox *t = temp->tc;

    stack_top_email = stack_top_email->next;

    free(temp);

    return t;
}

void push_email(inbox *t) {                 /* push */
    stack_node_email *n = malloc(sizeof(stack_node_email));
    if (!n) return;
    n->tc = t;
    n->next = stack_top_email;
    stack_top_email = n;
}



void free_stack_email(void) {
    while (stack_top_email) {
        stack_node_email *n = stack_top_email;
        stack_top_email = n->next;
        free(n);
    }
}



  



void init_see_email(inbox *p, inbox **screen){
	int i=0;
	inbox *q;
	q=p;
	while(q!=NULL && i<10){
	screen[i]=q;
	q=q->next;
	i+=1;
	}
	if(i!=0){
            latest_2=screen[i-1];

	}
	while (i<10){
	screen[i]=NULL;
	i++;
	}
	return;
	}

void in_sender(WINDOW *leg,char *c_name,int *flag){         //changed
    werase(leg);
    curs_set(1);
    int x,y;
    wattron(leg,COLOR_PAIR(2));
    mvwprintw(leg,2,COLS/5,"please inter the sender name:");
    wattroff(leg,COLOR_PAIR(2));
    getyx(leg,x,y);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,10,COLS/2-30,"inter to conferm");
    mvwprintw(leg,10,COLS/2+25,"ESC:exit");
    wattroff(leg,COLOR_PAIR(5));
    read_TUI(leg,c_name,32,x,y+1,flag);
    curs_set(0);




}
void in_subject(WINDOW *leg,char *c_name,int *flag){         //changed
    werase(leg);
    curs_set(1);
    int x,y;
    wattron(leg,COLOR_PAIR(2));
    mvwprintw(leg,2,COLS/5,"please inter the subject name:");
    wattroff(leg,COLOR_PAIR(2));
    getyx(leg,x,y);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,10,COLS/2-30,"inter to conferm");
    mvwprintw(leg,10,COLS/2+25,"ESC:exit");
    wattroff(leg,COLOR_PAIR(5));
    read_TUI(leg,c_name,32,x,y+1,flag);
    curs_set(0);




}










void print_leg_email(WINDOW *leg){                           //changed
    werase(leg);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,2,COLS/5,"D:deleat");
    mvwprintw(leg,2,COLS/2-5,"A:add");
	mvwprintw(leg,2,COLS*3/5,"s:sort");
	
	
    mvwprintw(leg,4,COLS/5,"ESC:exit");
	mvwprintw(leg,4,COLS/2-5,"z:serch_by_sender");
	mvwprintw(leg,4,COLS*3/5,"g:serch_by_subject");
	
	 mvwprintw(leg,6,COLS/5,"i:inspect");
	 mvwprintw(leg,6,COLS/2-5,"b:back");
	 mvwprintw(leg,6,COLS*3/5,"l:free_all");
	 
	 mvwprintw(leg,8,COLS/5,"m:mark_read");
	  mvwprintw(leg,8,COLS/2-5,"c:count_messeges");
	  mvwprintw(leg,8,COLS*3/5,"u:count_unread");
	 
	
    wattroff(leg,COLOR_PAIR(5));
    return;


}
void print_leg_serch(WINDOW *leg){
	werase(leg);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,2,COLS/5,"i:inspect");
    mvwprintw(leg,2,COLS/2-5,"esc:exit");
	mvwprintw(leg,2,COLS*3/5,"<-:go_back");
}
void print_serch_leg(WINDOW *leg){
    werase(leg);

    wattron(leg,COLOR_PAIR(5));
    mvwprintw(leg,2,COLS/2-32,"k:back");
    mvwprintw(leg,2,COLS/2+20,"i:inspect");
    mvwprintw(leg,6,COLS/2-5,"ESC:exit");
    wattroff(leg,COLOR_PAIR(5));
    return;
}
void print_empty_email(WINDOW *leg){								//changed
    werase(leg);

    wattron(leg,COLOR_PAIR(6));
    mvwprintw(leg,2,COLS/5,"no email avalable please add one by pressing a/A");
    mvwprintw(leg,6,COLS/2-5,"ESC:exit");

    wattroff(leg,COLOR_PAIR(6));
      return;


}
void print_count_emails(WINDOW *leg,int x){
	werase(leg);
	mvwprintw(leg,0,0,"all_emails=%d   ",x);
	
	return;
}
void print_count_unread(WINDOW *leg,int x){
	werase(leg);
	mvwprintw(leg,0,0,"unread_emails=%d   ",x);
	
	return;
}	
	
	
	


void up_down_sort(WINDOW *leg){
    werase(leg);
    wattron(leg,COLOR_PAIR(5));

    mvwprintw(leg,2,COLS/2-30,"please chose if the sort is assending or desssending");
    mvwprintw(leg,6,COLS/2-14,"UP_ARROW:assending");
    mvwprintw(leg,6,COLS/2+6,"DOWN_ARROW:dessending");
    wattroff(leg,COLOR_PAIR(5));
    return;
}





void fill_window_email(inbox **screen,WINDOW *scr,int select_2,int *position){      //changed
	int COLLS= getmaxx(scr);
	int i;
	mvwhline(scr,2,1,ACS_HLINE,COLLS);

	for ( i=2;i<=10;i++){

	mvwhline(scr,i*2,1,ACS_HLINE,COLLS-5);

	}
	mvwvline(scr,3,COLLS-3,ACS_VLINE,19);
	wbkgd(scr,COLOR_PAIR(3));


	wattron(scr,COLOR_PAIR(4));
	mvwprintw(scr,1,2,"sender name:");
	mvwprintw(scr,1,COLLS/2-20,"id:");
	mvwprintw(scr,1,COLLS-30,"date:");
	mvwprintw(scr,1,COLLS-8,"read");
	
	
	
	wattroff(scr,COLOR_PAIR(4));

	i=1;
	while(i<=10 && screen[i-1]!=NULL){
		if(screen[select_2-1]->email.r_status==0){	
		
			if ( select_2==i){
			del_win(scr,i*2+1,2,COLLS-5);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-20,"%d",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-30,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			
			mvwchgat(scr,i*2+1,2,COLLS-6,A_NORMAL,4,NULL);
			}else{
			del_win(scr,i*2+1,2,COLLS-4);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-20,"%d",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-30,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			
			}
		}else{
			
			if ( select_2==i){
			del_win(scr,i*2+1,2,COLLS-5);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-8,"%s",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-20,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			
			mvwchgat(scr,i*2+1,2,COLLS-6,A_NORMAL,4,NULL);
			mvwchgat(scr,i*2+1,2,COLLS-6,A_BOLD,4,NULL);
			}else{
			del_win(scr,i*2+1,2,COLLS-4);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-8,"%s",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-20,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			mvwchgat(scr,i*2+1,2,COLLS-6,A_BOLD,4,NULL);
			
			}
		}
	

		i+=1;
	}
	while(i<=10){
	del_win(scr,i*2+1,2,COLLS-4);
	mvwprintw(scr,i*2+1,2,"-");

	i+=1;

	}
	i=0;
	while(i<=18 ){
	if (position[i]==1){
	mvwaddch(scr,i+3,COLLS-2,' '| A_REVERSE);

	}else{
		mvwaddch(scr,i+3,COLLS-2,' '| A_NORMAL);
	}
	i+=1;
	}
	wrefresh(scr);
	return;
}

    void inbox_meneu( int *phase){         //changed
		
		inbox *temp;
		char buff[32];
		int *flag_ser;
		
		int s_bar[19]={1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
		inbox *see_now[10];
		head_pack *temp_2;
		
		
	   
		WINDOW *scroll =newwin(23,COLS*3/5,13,COLS/5);
		WINDOW *legend =newwin(23,COLS,40,0);
		WINDOW *count  =newwin(3,30,37,COLS/5);
		bkgd(COLOR_PAIR(1));
		wbkgd(legend,COLOR_PAIR(2));
		box(scroll,0,0);
		int i;
		attron(COLOR_PAIR(1));

		mvprintw(0,COLS/2-20,"____ __  __   _   ___ _     ____  ");
		mvprintw(1,COLS/2-20,"|____|  \\/  | / \\ |_ _| |   / ___| ");
		mvprintw(2,COLS/2-20,"| _| | |\\/| |/ _ \\ | || |   \\___ \\ ");
		mvprintw(3,COLS/2-20," |___| |  | / ___ \\| || |___ ___) |");
		mvprintw(4,COLS/2-20,"|____|_|  |/_/   \\_\\___|_____|____/");
		attroff(COLOR_PAIR(1));
		attron(COLOR_PAIR(2));
		mvprintw(4,1,"Gacem , Mohamed Zkaria , Group 4, 252531727419");
		mvprintw(4,COLS-47,"Nechem , Abderrahmane , Group 4, 252531797017");
		mvprintw(6,1,"Benkhaled ,  Ali , Group 4, 252531295411");
		mvprintw(6,COLS-47,"Meddah, Yacine , Group 4, 25253170002");

		mvhline(8,0,ACS_HLINE,COLS);
		attroff(COLOR_PAIR(2));
		flag_ser = &flag_serch;
		mvprintw(12,COLS/5," folder: %s",head_test->test_case_name);
		refresh();

		

		init_see_email(first,see_now);
		while(1){
			init_see_email(first,see_now);                   //redandant decide later
			bar(s_bar,main_head_phase->total_emails,total_steps_2,19);
			fill_window_email(see_now,scroll,select_2,s_bar);
			print_leg_email(legend);
			wrefresh(legend);
		 

			if(flag_serch==0){
				while (latest_2==NULL){
					print_empty_email(legend);
					wrefresh(legend);
					int key= getch();
					print_empty_email(legend);
					wrefresh(legend);
						if (key=='a'||key=='A'){
								
								*phase=3;
								passed=NULL;
								return;
								

								

						}else if(key==27){
									*phase=0;
									return;
						}else if (key=='b'){
							*phase=1;
							return;
						}
			

				}
				bar(s_bar,main_head_phase->total_emails,total_steps_2,19);
				fill_window_email(see_now,scroll,select_2,s_bar);
				refresh();
				print_leg_email(legend);
				wrefresh(legend);
				


				int key = getch();
				if (key==KEY_UP){
						print_leg_email(legend);
						wrefresh(legend);
						temp=pop_email(); //backend
						if(temp){
							if (select_2==1){

								//shift_down(see_now,temp); idk if we need it
								
								first=temp;
								total_steps+=1;
								
								
							}else{
								select_2-=1;
								total_steps-=1;
							}
						}else if(see_now[0]!=see_now[select_2-1]){
								select_2-=1;
								total_steps-=1;
						}
				}else if(key==KEY_DOWN){
						wrefresh(legend);
						if(latest_2->next){
							if(select_2==10){
							//shift_up(see_now,latest_2->next);
							//latest_2 = latest_2->next;
							push_email(first);
							first=first->next;
							total_steps+=1;

								}else{
									select_2+=1;
									total_steps+=1;
								}
								
						}else if(latest_2!=see_now[select_2-1]){
							 select_2+=1;
							 total_steps+=1;
						}
							
				}else if(key==27){
						*phase=0;
						free_stack(); //backend
						 return;
				}else if(key=='\n'){
						passed=see_now[select_2-1];
						first=see_now[0];
						*phase=4;
					
						return;
				} else if(key=='a'||key=='A'){
						up_down(legend);
						wrefresh(legend);
						pos=up_or_down(legend);
						wrefresh(legend);
						*phase=3;
						passed=see_now[select_2-1];
						return;
						

				} else if(key=='d'||key=='D'){
						delete_at_id(main_head_phase->main_head,see_now[select_2-1]->email.id); //backend
						select_2=1;
						total_steps_2=1;
						
						init_see_email(main_head_phase->main_head,see_now);
						//sorry other way is complicatted
						free_stack();
							continue;
				}else if(key=='s'){
					up_down_sort(legend);
					pos=up_or_down(legend);
					if(pos==0){
						main_head_phase->main_head=sort_by_date_asc(main_head_phase->main_head);
						return;
					}else{
						main_head_phase->main_head=sort_by_date_desc(main_head_phase->main_head);
						return;
					}
				}else if(key=='z'){
					in_sender(legend,buff,flag_ser);
					if (flag_serch){
						
						in_sender(legend,buff,flag_ser);
						serch_head_phase->main_head=search_by_sender(main_head_phase->main_head,buff);
						serch_head_phase->total_emails=count_messages(serch_head_phase->main_head);
						// size no set properly
						first_2=serch_head_phase->main_head;
						first=see_now[0];
						select_2=1;
						total_steps=0;
						continue;
									//come back here
					}else{
						continue;
					}
				}else if(key=='g'){
					in_subject(legend,buff,flag_ser);
					if (flag_serch){
						
						in_subject(legend,buff,flag_ser);
						serch_head_phase->main_head=search_by_sender(main_head_phase->main_head,buff);
						serch_head_phase->total_emails=count_messages(serch_head_phase->main_head);
						first_2=serch_head_phase->main_head;
						first=see_now[0];
						select_2=1;
						total_steps=0;
						continue;
									//come back here	
					}else{
						 continue;
					}
				}else if(key=='i'){
					passed=see_now[select_2-1];
					first=see_now[0];
					*phase=4;
					
					return;
				}else if(key=='l'){
					free_memory(&(main_head_phase->main_head));
					*phase=1;
					return;
				}else if(key=='m'){
					see_now[select_2-1]->email.r_status=1;
					first=see_now[0];
					continue;
				}else if(key=='c'){
					print_count_emails(count,main_head_phase->total_emails);
					wrefresh(count);
					
				}else if(key=='u'){
					print_count_unread(count,count_unread(main_head_phase->main_head));
					wrefresh(count);
				}else if(key==KEY_LEFT){
					*phase=1;
					return;
				}
			}else{
				
				init_see_email(first_2,see_now);
				bar(s_bar,total_case,serch_head_phase->total_emails,19);
				fill_window_email(see_now,scroll,select_2,s_bar);
				refresh();
				print_leg_serch(legend);
				wrefresh(legend);
				int key=getch();
				if (key==KEY_UP){
						
						print_leg_email(legend);
						wrefresh(legend);
						temp=pop_email(); //backend
						if(temp){
							if (select_2==1){

								//shift_down(see_now,temp);
								first_2=temp;
								total_steps+=1;
							}else{
								select_2-=1;
								total_steps-=1;
							}
						}else if(see_now[0]!=see_now[select_2-1]){
								select_2-=1;
								total_steps-=1;
						}
				}else if(key==KEY_DOWN){
						wrefresh(legend);
						if(latest_2->next){
							if(select_2==10){
							//shift_up(see_now,latest_2->next);
							push_email(first_2);
							total_steps+=1;
							first_2=see_now[0];

								}else{
									select_2+=1;
									total_steps+=1;
								}
								
						}else if(latest_2!=see_now[select_2-1]){
							 select_2+=1;
							 total_steps+=1;
						}
				}else if(key=='i'){
					*phase=4;
					first_2=see_now[0];
					passed=see_now[select_2-1];
					pos=4;
				}else if(key==27){
						*phase=0;
						free_stack(); //backend
						 return;
				}else if (key=='b'){
				
						*phase=2;
						return;
				}
			}			
		}
	}
void print_email(WINDOW *W1,WINDOW *W2,WINDOW *W3,Email p){
	werase(W1);
	werase(W2);
	werase(W3);
	mvwprintw(W1,0,4,"%s",p.s_name);
	mvwprintw(W2,0,4,"%s",p.subject);
	mvwprintw(W3,0,4,"%s",p.body);
	wrefresh(W1);
	wrefresh(W2);
	wrefresh(W3);
	
}
void print_leg_pha3(WINDOW *W,int x){
	werase(W);
	mvwprintw(W,0,0,"esc:exit");
	mvwprintw(W,2,0,"<-: bo_back");
	if(x==0){
		mvwprintw(W,4,0,"e;edit");
	}
}

void read_TUI_2(WINDOW *scr, char* buf,int size,int x, int y,int *back_flag,int *total ){
		
        
        
        int key;
        int len = strlen(buf);
        wmove(scr,x,y);
		wclrtobot(scr);
		wprintw(scr,"%s",buf);
        while (1){
            key=wgetch(scr);
            if (key==4){break;}
            if ((key == KEY_BACKSPACE || key == 8 || key == 127 ) && len!=0){
                buf[len-1]='\0';

				wmove(scr,x,y);
				wclrtobot(scr);
				wprintw(scr,"%s",buf);
            	len-=1;


            }else if(key=='\n'){
				*back_flag=1;
				return;
			}else if(key==27){
				*back_flag=-1;
				return;
		
			}else if (key==KEY_UP){
				*total-=1;
				return;
			}else if(key==KEY_DOWN){
				*total+=1;
				return;
			}else if (key==KEY_LEFT){
				*back_flag=2;
				return;
				
			}else if(len<size-1 && key!=KEY_BACKSPACE && key!=8 && key!=127){

	
                buf[len]=key;
				buf[len+1]='\0';
                len+=1;

                wmove(scr,x,y);
				wclrtobot(scr);
				wprintw(scr,"%s",buf);

           }
		}
	
}
int modulo(int a, int b){
	return ((a%b)+b)%b;
}
void loop_edit(WINDOW *W1,WINDOW *W2, WINDOW *W3,char *buff_body,  char *buff_sub , char *buff_sen, int *flag){
	int *Total=malloc(sizeof(int));
	*Total=0;
	char buff_1[256];
	char buff_2[32];
	char buff_3[32];
	strcpy(buff_1,buff_body);
	strcpy(buff_2,buff_sub);
	strcpy(buff_3,buff_sen);
	
	while(1){
		int x=modulo(*Total,3);
		if(*flag==-1){
			return;
		}else if(*flag==1){
			strcpy(buff_body,buff_1);
			strcpy(buff_sub,buff_2);
			strcpy(buff_sen,buff_3);
			return;
		}else if(*flag==2){
			return;
		}else if(x==0){
			wbkgd(W1,COLOR_PAIR(4));
			read_TUI_2(W1,buff_3,32,0,4,flag,Total);
			mvprintw(0,0,"hzllo");
			wbkgd(W1,COLOR_PAIR(7));
			wrefresh(W1);
		}else if (x==1){
			wbkgd(W2,COLOR_PAIR(4));
			read_TUI_2(W2,buff_2,32,0,4,flag,Total);
			wbkgd(W2,COLOR_PAIR(7));
			wrefresh(W2);
		}else if(x==2){
			wbkgd(W3,COLOR_PAIR(4));
			read_TUI_2(W3,buff_1,256,0,4,flag,Total);
			wbkgd(W3,COLOR_PAIR(7));
			wrefresh(W3);
	    }
	}	
	
}	
	
void menu_inspect(int *phase){
	erase();
	refresh();
	char buf_1[256];
	char buf_2[32];
	char buf_3[32];
	WINDOW *w1=newwin(5,COLS*2/3,13,COLS/6);
	WINDOW *w2=newwin(5,COLS*2/3,19,COLS/6);
	WINDOW *w3=newwin(25,COLS*2/3,25,COLS/6);
	WINDOW *leggend_2=newwin(20,20,LINES/2-15,COLS/6+2);
	keypad(w1, TRUE);
	keypad(w2, TRUE);
	keypad(w3, TRUE);
	int *Flag=malloc(sizeof(int));
	Email temp;
	if (passed!= NULL){
	temp=passed->email;
	}
	*Flag=0;
	if(*phase==4){
		print_leg_pha3(leggend_2,0);
		wrefresh(leggend_2);
		while(1){
			print_email(w1,w2,w3,temp);
			int key=getch();
			if (key==KEY_LEFT){
				*phase=2;
				return;
			}else if(key==27){
				*phase=0;
				return;
			}else if(key=='e'){
				loop_edit(w1,w2,w3,buf_1,buf_2,buf_3,Flag);
				if (*Flag==-1){
					*phase=0;
					return;
				}else if(*Flag==1){
					main_head_phase->main_head=edit_by_id(main_head_phase->main_head,passed->email.id,buf_2,buf_1);
					strcpy(passed->email.s_name,buf_3);
					
					*phase=2;
					return;
			    }
			}
		}
					
		
	}else{
			print_leg_pha3(leggend_2,1);
			wrefresh(leggend_2);
			
			buf_1[0]='\0';
			buf_2[0]='\0';
			buf_3[0]='\0';
			loop_edit(w1,w2,w3,buf_1,buf_2,buf_3,Flag);
			if(*Flag==-1){
				*phase=0;
				return;
			}else if(*Flag==2){
				*phase=2;
				return;
			}else if(*Flag==1){
				strcpy(temp.body,buf_1);
				strcpy(temp.subject,buf_2);
				strcpy(temp.s_name,buf_3);
				
				if (passed!=NULL){
					main_head_phase->main_head=insert_at_id(main_head_phase->main_head,temp,passed->email.id,pos);
				}
				else{
					main_head_phase->main_head=add_message(main_head_phase->main_head,temp);
					first=main_head_phase->main_head;
				}
				*phase=2;
				return;
				
			}	
	}
	free(Flag);
}







