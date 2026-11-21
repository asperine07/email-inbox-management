#include <stdio.h>
#include "inbox.h"

int main(void) {
    int *phase_global=malloc(sizeof(int));
	*phase_global=1;
	
	
	
    
    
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
	while(1){
		if(*phase_global==1){
			test_case_meneu(phase_global);
			first=main_head_phase->main_head;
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
	
