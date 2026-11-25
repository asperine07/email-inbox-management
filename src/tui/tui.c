#include <ncurses.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "inbox.h"
#include <time.h>


typedef struct stack_node {
    test_case *tc;
    struct stack_node *next;
}stack_node;
typedef struct stack_node_email {
    inbox *tc;
    struct stack_node_email *next;
}stack_node_email;


int total_case = 0; 
int select=1;
test_case *latest;
test_case *first_0;
test_case *head_test;


static stack_node *stack_head_1 = NULL;
static stack_node_email *stack_head_2 = NULL;
static stack_node_email *stack_head_3 = NULL;
int *phase;
int flag_serch=0;
int pos;
int select_2=1;
 int total_steps=1;
 int total_steps_2=1;
 int select_3=1;

inbox *first;
inbox *first_2;
inbox *latest_2;
inbox *passed;
head_pack *main_head_phase;
head_pack *serch_head_phase;
	void set_date(Email *p){
		time_t now=time(NULL);
		struct tm *local= localtime(&now);
		p->r_date.year=local->tm_year+1900;
		p->r_date.month=local->tm_mon+1;
		p->r_date.day=local->tm_mday;
		p->r_status=false;
	}
	void save(){
		FILE *f=fopen("data.email","wb");
		if (!f){perror("fopen");
		return;}
		test_case *p=head_test;
		head_pack *h;
		inbox *q;
		
		while(p!=NULL){
			
			q=p->cases->main_head;
			fwrite(&p->test_case_name,sizeof(p->test_case_name),1,f);
			fwrite(&p->cases->total_emails,sizeof(int),1,f);
				
				while (q!=NULL){
					fwrite(&q->email,sizeof(q->email),1,f);
					q=q->next;
				}
			p=p->next;
		}
		fclose(f);
	}
	void set_up(test_case **head ){
		test_case *p=NULL;
		
		inbox *q=NULL;
		char buff_1[32];
		Email buff_2;
		int counter;
		
		FILE *f=fopen("data.email","rb");
		if (!f){
			f=fopen("data.email","wb");
			fclose(f);
			f=fopen("data.email","rb");
		}
		if (fread(buff_1,32,1,f)==1){
			add_case(head,p,buff_1,0);
			p=*head;
			
			fread(&counter,sizeof(int),1,f);
			p->cases->total_emails=counter;
			while(counter>0){
				fread(&buff_2,sizeof(Email),1,f);
				p->cases->main_head=insert_at_end(p->cases->main_head,buff_2);
				counter-=1;
			}
		}else {
			fclose(f);
			return;
		}
		while (fread(buff_1,32,1,f)==1){
			add_case(head,p,buff_1,0);
			fread(&counter,sizeof(int),1,f);
			p=p->next;
			p->cases->total_emails=counter;
			while(counter>0){
				fread(&buff_2,sizeof(Email),1,f);
				p->cases->main_head=insert_at_end(p->cases->main_head,buff_2);
				counter-=1;
			}
			
		}
		
		
			fclose(f);
			return;
	}
void push_case(test_case *neww){
	stack_node *p=malloc(sizeof(stack_node));
	p->tc=neww;
	p->next=stack_head_1;
	stack_head_1=p;
	return ;
}
test_case *pop_case(){
	if(stack_head_1==NULL){
		return NULL;
	}
	stack_node *p;
	p=stack_head_1;
	stack_head_1=stack_head_1->next;
	return p->tc;
}
void push_email(inbox *neww){
	stack_node_email *p=malloc(sizeof(stack_node_email));
	p->tc=neww;
	p->next=stack_head_2;
	stack_head_2=p;
	return ;
}
inbox *pop_email(){
	if(stack_head_2==NULL){
		return NULL;
	}
	stack_node_email *p;
	p=stack_head_2;
	stack_head_2=stack_head_2->next;
	return p->tc;
}
void push_seach(inbox *neww){
	stack_node_email *p=malloc(sizeof(stack_node_email));
	p->tc=neww;
	p->next=stack_head_3;
	stack_head_3=p;
	return ;
}
inbox *pop_seach(){
	if(stack_head_3==NULL){
		return NULL;
	}
	stack_node_email *p;
	p=stack_head_3;
	stack_head_3=stack_head_3->next;
	return p->tc;
}
void free_stack_case(){
	stack_node *p;
	stack_node *q;
	if (stack_head_1==NULL){
		return;
	}
	q=stack_head_1->next;
	while(q!=NULL){
		p=q->next;
		free(q);
		q=p;
	}
	return;
}
void free_stack_email(){
	stack_node_email *p;
	stack_node_email *q;
	if (stack_head_2==NULL){
		return;
	}
	q=stack_head_2->next;
	while(q!=NULL){
		p=q->next;
		free(q);
		q=p;
	}
	return;
}
void free_stack_search(){
	stack_node_email *p;
	stack_node_email *q;
	if (stack_head_3==NULL){
		return;
	}
	q=stack_head_3->next;
	while(q!=NULL){
		p=q->next;
		free(q);
		q=p;
	}
	return;
}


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
        if (c>=x && c<=y){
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
    mvwprintw(leg,2,COLS/5,"no email_folder avalable please add one by pressing A");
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
		WINDOW *legend =newwin(12,COLS-10,40,2);
		bkgd(COLOR_PAIR(1));
		wbkgd(legend,COLOR_PAIR(2));
		box(scroll,0,0);
		int i;
		attron(COLOR_PAIR(1));
		border(0,0,0,0,0,0,0,0);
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
	 


        while (first_0==NULL){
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
                            add_case(&head_test,0,buff,0);//backend
							first_0=head_test;
							init_see(head_test, see_now);
							refresh();


                        }

                }else if(key==27){
		*phase=0;
		return;
				}else if(key='v'){
					save();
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
			 //backend
			if(stack_head_1){
				
				if (select==1){
				temp=pop_case();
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
				push_case(first_0);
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
			free_stack_case(); //backend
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
                add_case(&head_test,see_now[select-1],buff,pos);
				if(pos){
					total_case+=1;
				}
				
	} else if(key=='d'||key=='D'){
				  if(see_now[select-1]==head_test && head_test!=NULL){
							head_test=head_test->next;
							first_0=head_test;
							free(head_test);
							total_case-=1;
							total_steps-=1;
							continue;
						}
					if(head_test==NULL){
						continue;
					}
			
			    delete_case(&head_test,see_now[select-1]); //backend
			    select=1;
			    total_steps=1;
				total_case-=1;
			    init_see(head_test,see_now);
				//sorry other way is complicatted
				free_stack_case();
			    free_all();
			    continue;
	}else if(key=='v'){
				save();
	}

        refresh();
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
    mvwprintw(leg,2,COLS/2-20,"A:add");
	mvwprintw(leg,2,COLS*3/5,"s:sort");
	
	
    mvwprintw(leg,4,COLS/5,"ESC:exit");
	mvwprintw(leg,4,COLS/2-20,"z:serch_by_sender");
	mvwprintw(leg,4,COLS*3/5,"g:serch_by_subject");
	
	 mvwprintw(leg,6,COLS/5,"i:inspect");
	 mvwprintw(leg,6,COLS/2-20,"<-:back");
	 mvwprintw(leg,6,COLS*3/5,"l:free_all");
	 
	 mvwprintw(leg,8,COLS/5,"m:mark_read");
	  mvwprintw(leg,8,COLS/2-20,"c:count_messeges");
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
	mvwprintw(leg,0,0,"all_emails == %d   ",x);
	
	return;
}
void print_count_unread(WINDOW *leg,int x){
	werase(leg);
	mvwprintw(leg,0,0,"unread_emails == %d   ",x);
	
	return;
}	
	
	

void up_down_sort(WINDOW *leg){
    werase(leg);
    wattron(leg,COLOR_PAIR(5));

    mvwprintw(leg,2,COLS/2-35,"please chose if the sort is assending or desssending");
    mvwprintw(leg,6,COLS/2-20,"UP_ARROW:assending");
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
		if(!screen[i-1]->email.r_status){	
		
			if ( select_2==i){
			del_win(scr,i*2+1,2,COLLS-5);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-20,"%d",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-30,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			mvwprintw(scr,i*2+1,COLLS-8,"no");
			mvwchgat(scr,i*2+1,2,COLLS-6,A_NORMAL,4,NULL);
			}else{
			del_win(scr,i*2+1,2,COLLS-4);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-20,"%d",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-30,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			mvwprintw(scr,i*2+1,COLLS-8,"no");
			}
		}else{
			
			if ( select_2==i){
			del_win(scr,i*2+1,2,COLLS-5);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-20,"%d",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-30,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			mvwprintw(scr,i*2+1,COLLS-8,"yes");
			mvwchgat(scr,i*2+1,2,COLLS-6,A_NORMAL,4,NULL);
			mvwchgat(scr,i*2+1,2,COLLS-6,A_BOLD,4,NULL);
			}else{
			del_win(scr,i*2+1,2,COLLS-4);
			mvwprintw(scr,i*2+1,2,"%s",screen[i-1]->email.s_name);
			mvwprintw(scr,i*2+1,COLLS/2-20,"%d",screen[i-1]->email.id);
			mvwprintw(scr,i*2+1,COLLS-30,"%d/%d/%d",screen[i-1]->email.r_date.year,screen[i-1]->email.r_date.month,screen[i-1]->email.r_date.day);
			mvwprintw(scr,i*2+1,COLLS-8,"yes");
			mvwchgat(scr,i*2+1,2,COLLS-6,A_BOLD,3,NULL);
			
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
		WINDOW *legend =newwin(12,COLS-10,40,2);
		WINDOW *count  =newwin(3,30,37,COLS/5);
		bkgd(COLOR_PAIR(1));
		wbkgd(legend,COLOR_PAIR(2));
		box(scroll,0,0);
		int i;
		attron(COLOR_PAIR(1));
		border(0,0,0,0,0,0,0,0);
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
				while (first==NULL){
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
						 //backend
						if(stack_head_2){
							
							if (select_2==1){
								temp=pop_email();
								//shift_down(see_now,temp); idk if we need it
								
								first=temp;
								total_steps_2+=1;
								
								
							}else{
								select_2-=1;
								total_steps_2-=1;
							}
						}else if(see_now[0]!=see_now[select_2-1]){
								select_2-=1;
								total_steps_2-=1;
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
									total_steps_2+=1;
								}
								
						}else if(latest_2!=see_now[select_2-1]){
							 select_2+=1;
							 total_steps+=1;
						}
							
				}else if(key==27){
						*phase=0;
						free_stack_email(); //backend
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
						main_head_phase->main_head=main_head_phase->main_head-=1;
					    if(see_now[select_2-1]==main_head_phase->main_head && main_head_phase->main_head!=NULL){
							
							main_head_phase->main_head=main_head_phase->main_head->next;
							free(main_head_phase->main_head);
							first=main_head_phase->main_head;
							continue;
						}
						if(main_head_phase->main_head==NULL){
						continue;
					}
						delete_at_id(main_head_phase->main_head,see_now[select_2-1]->email.id); //backend
						select_2=1;
						total_steps_2=1;
						main_head_phase->total_emails=main_head_phase->total_emails-1;
						init_see_email(main_head_phase->main_head,see_now);
						//sorry other way is complicatted
						free_stack_case();
							continue;
				}else if(key=='s'){
					up_down_sort(legend);
					pos=up_or_down(legend);
					if(pos==0){
						main_head_phase->main_head=sort_by_date_asc(main_head_phase->main_head);
						first=main_head_phase->main_head;
						return;
					}else{
						main_head_phase->main_head=sort_by_date_desc(main_head_phase->main_head);
						first=main_head_phase->main_head;
						return;
					}
				}else if(key=='z'){
					in_sender(legend,buff,flag_ser);
					if (flag_serch){
						
						//in_sender(legend,buff,flag_ser);
						serch_head_phase->main_head=search_by_sender(main_head_phase->main_head,buff);
						serch_head_phase->total_emails=count_messages(serch_head_phase->main_head);
						// size no set properly
						first_2=serch_head_phase->main_head;
						first=see_now[0];
						select_3=1;
						total_steps_2=0;
						continue;
									//come back here
					}else{
						continue;
					}
				}else if(key=='g'){
					in_subject(legend,buff,flag_ser);
					if (flag_serch){
						
						//in_subject(legend,buff,flag_ser);
						serch_head_phase->main_head=search_by_subject(main_head_phase->main_head,buff);
						serch_head_phase->total_emails=count_messages(serch_head_phase->main_head);
						first_2=serch_head_phase->main_head;
						first=see_now[0];
						select_3=1;
						total_steps_2=0;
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
				}else if(key=='v'){
					save();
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
						 //backend
						if(stack_head_3){
							
							if (select_3==1){
								temp=pop_seach();
								//shift_down(see_now,temp);
								first_2=temp;
								total_steps+=1;
							}else{
								select_3-=1;
								total_steps_2-=1;
							}
						}else if(see_now[0]!=see_now[select_3-1]){
								select_2-=1;
								total_steps_2-=1;
						}
				}else if(key==KEY_DOWN){
						wrefresh(legend);
						if(latest_2->next){
							if(select_3==10){
							//shift_up(see_now,latest_2->next);
							push_seach(first_2);
							total_steps+=1;
							first_2=see_now[0];

								}else{
									select_2+=1;
									total_steps_2+=1;
								}
								
						}else if(latest_2!=see_now[select_3-1]){
							 select_3+=1;
							 total_steps_2+=1;
						}
				}else if(key=='i'){
					*phase=4;
					first_2=see_now[0];
					passed=see_now[select_3-1];
					pos=4;
				}else if(key==27){
						*phase=0;
						free_stack_search(); //backend
						 return;
				}else if (key==KEY_LEFT){
						flag_serch=0;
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
	mvwprintw(W,0,15,"<-: bo_back");
	if(x==0){
		mvwprintw(W,0,30,"e;edit");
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
			curs_set(1);
			read_TUI_2(W1,buff_3,32,0,4,flag,Total);
			wbkgd(W1,COLOR_PAIR(7));
			curs_set(0);
			wrefresh(W1);
		}else if (x==1){
			wbkgd(W2,COLOR_PAIR(4));
			curs_set(1);
			read_TUI_2(W2,buff_2,32,0,4,flag,Total);
			wbkgd(W2,COLOR_PAIR(7));
			curs_set(0);
			wrefresh(W2);
		}else if(x==2){
			wbkgd(W3,COLOR_PAIR(4));
			curs_set(1);
			read_TUI_2(W3,buff_1,256,0,4,flag,Total);
			wbkgd(W3,COLOR_PAIR(7));
			curs_set(0);
			wrefresh(W3);
	    }
	}	
	
}	
	
void menu_inspect(int *phase){
	erase();
	refresh();
	mvprintw(1, COLS/2 - 37, "\t _____ __  __    _    ___ _       _____ ____ ___ _____ ___  ____    ");
	mvprintw(2, COLS/2 - 37, "\t| ____|  \\/  |  / \\  |_ _| |     | ____|  _ \\_ _|_   _/ _ \\|  _ \\  ");
	mvprintw(3, COLS/2 - 37, "\t|  _| | |\\/| | / _ \\  | || |     |  _| | | | | |  | || | | | |_) | ");
	mvprintw(4, COLS/2 - 37, "\t| |___| |  | |/ ___ \\ | || |___  | |___| |_| | |  | || |_| |  _ <  ");
	mvprintw(5, COLS/2 - 37, "\t|_____|_|  |_/_/   \\_\\___|_____| |_____|____/___| |_| \\___/|_| \\_\\ ");
	char buf_1[256];
	char buf_2[32];
	char buf_3[32];
	WINDOW *w1=newwin(5,COLS*2/3,13,COLS/6);
	WINDOW *w2=newwin(5,COLS*2/3,19,COLS/6);
	WINDOW *w3=newwin(25,COLS*2/3,25,COLS/6);
	WINDOW *w4=newwin(7,COLS*2/3+2,12,COLS/6-1);
	WINDOW *w5=newwin(7,COLS*2/3+2,18,COLS/6-1);
	WINDOW *w6=newwin(27,COLS*2/3+2,24,COLS/6-1);
	WINDOW *leggend_2=newwin(1,45,10,COLS/6+2);
	border(0,0,0,0,0,0,0,0);
	box(w4,0,0);
	box(w5,0,0);
	box(w6,0,0);
	
	refresh();
	wrefresh(w4);
	wrefresh(w5);
	wrefresh(w6);
	mvprintw(12,COLS/6+3,"sender_name");
	mvprintw(18,COLS/6+3,"subject");
	mvprintw(24,COLS/6+3,"body");
	refresh();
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
		
		passed->email.r_status=true;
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
				strcpy(buf_1,temp.body);
				strcpy(buf_2,temp.subject);
				strcpy(buf_3,temp.s_name);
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
		set_date(&temp);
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
				main_head_phase->total_emails=main_head_phase->total_emails+1;
				
				if (passed!=NULL){
					if(passed->next || pos==1){
						if(passed!=main_head_phase->main_head){
							main_head_phase->main_head=insert_at_id(main_head_phase->main_head,temp,passed->email.id,pos);
						}else if (pos==0){
							main_head_phase->main_head=insert_at_id(main_head_phase->main_head,temp,passed->next->email.id,1);
							
						}else{
							main_head_phase->main_head=insert_at_id(main_head_phase->main_head,temp,passed->email.id,pos);
							first=main_head_phase->main_head;
						}
						
					
					}else{
						main_head_phase->main_head=insert_at_end(main_head_phase->main_head,temp);
					}
				}else {
					main_head_phase->main_head=add_message(main_head_phase->main_head,temp);
					first=main_head_phase->main_head;
				}
				*phase=2;
				return;
					
		}
			
				
				
	}
	free(Flag);
}


int main(void) {
    int *phase_global=malloc(sizeof(int));
	*phase_global=1;
	serch_head_phase=malloc(sizeof(head_pack));
	serch_head_phase->main_head=NULL;
    stack_head_1=NULL;
    stack_head_2=NULL;
	stack_head_3=NULL;
    initscr();start_color(); noecho(); cbreak(); keypad(stdscr, TRUE); curs_set(0);
	can_change_color();
	init_color(16,27,38,59);//b
	init_color(17,92,260,439);//bleu gray
	init_color(18,224,225,221);//
    init_pair(1,COLOR_YELLOW,17);
    init_pair(2,COLOR_WHITE,COLOR_BLACK);//legend
    init_pair(3,COLOR_WHITE,17);
    init_pair(4,COLOR_BLACK,COLOR_WHITE);
    init_pair(5,COLOR_WHITE,COLOR_BLACK);
    init_pair(6,COLOR_WHITE,COLOR_BLACK);
	init_pair(7,COLOR_WHITE,COLOR_BLACK);
	first_0=head_test;
	set_up(&head_test);
	first_0=head_test;
	while(1){
		if(*phase_global==1){
			test_case_meneu(phase_global);
			if(main_head_phase){
				first=main_head_phase->main_head;
			}
		}else if (*phase_global==0){
			return 0;
		}else if(*phase_global==2){
			inbox_meneu(phase_global);
		}else if (*phase_global==3){
			menu_inspect(phase_global);
			erase();
		}else if(*phase_global==4){
			menu_inspect(phase_global);
			erase();
			
		}
	}
   
endwin();
    return 0;


}
	



