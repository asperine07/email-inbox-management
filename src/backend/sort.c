#include "inbox.h"
/*
 * Member D: Sorting Operations
 */

// Ascending order

// Split the linked list into two halves
inbox* split(inbox *head) {
    inbox *fast, *slow;
    fast = slow =head;
    while(fast != NULL && fast->next != NULL) {
        fast = fast->next->next;
        if(fast != NULL) slow = slow->next;
    }
    
    // To save the next address
    inbox *temp = slow->next;
    slow->next = NULL;
    return temp;
}

// Merge the linked list into a sorted ascending list
inbox* mergeAscending(inbox *first, inbox *second) {
    
    // Base condition to quit the recursivety
    if(first == NULL) return second;
    if(second == NULL) return first;
    
    // Make the date into one variable
    uint32_t date1 = first->email.r_date.year * 10000 + first->email.r_date.month * 100 + first->email.r_date.day;
    uint32_t date2 = second->email.r_date.year * 10000 + second->email.r_date.month * 100 + second->email.r_date.day;
    
    if(date1 <= date2) {
        
        // Run the function recursively until the base condition is true 
        // then go up and link the addresses 
        first->next = mergeAscending(first->next, second);
        return first;

    } else {
        
        // The same thing as before 
        second->next = mergeAscending(second->next, first);
        return second;
    }
}

// Make each node to be sorted  
inbox* sortByDateAsc(inbox *head) {
    
    // Base condition to quit the recursivety
    if(head == NULL || head->next == NULL) return head;
    
    // A variable that take the second half address
    inbox *second = split(head);

    head = sortByDateAsc(head);
    second = sortByDateAsc(second);

    return mergeAscending(head, second);
}

// Do the same thing as above but in descending order

// Sort the linked list as desending order
inbox* mergeDescending(inbox *first, inbox *second) {
  
      // Base condition to quit the recursivety
      if(first == NULL) return second;
      if(second == NULL) return first;
  
      // Make the date into one variable
      uint32_t date1 = first->email.r_date.year * 10000 + first->email.r_date.month * 100 + first->email.r_date.day;
      uint32_t date2 = second->email.r_date.year * 10000 + second->email.r_date.month * 100 + second->email.r_date.day;
                                                                                                                         
      if(date1 >= date2) {                                                                                                          
          // Run the function recursively until the base condition is true 
          // then go up and link the addresses 
          first->next = mergeDescending(first->next, second);
          return first;

      } else {
  
          // The same thing as before 
          second->next = mergeDescending(second->next, first);

          return second;
      }
  }

// Make each node to be sorted 
inbox* sortByDateDesc(inbox *head) {

      // Base condition to quit the recursivety
      if(head == NULL || head->next == NULL) return head;

      // A variable that take the second half address
      inbox *second = split(head);

      head = sortByDateDesc(head);
      second = sortByDateDesc(second);

      return mergeDescending(head, second);
 }

