#include "inbox.h"
/*
 * Sorting Operations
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
inbox* merge_ascending(inbox *first, inbox *second) {

    // Base condition to quit the recursivety
    if(first == NULL) return second;
    if(second == NULL) return first;

    // Make the date into one variable
    uint64_t date1 = first->email.r_date.year * 10000000000 + first->email.r_date.month * 100000000 + first->email.r_date.day * 1000000 + first->email.r_date.hour * 10000 + first->email.r_date.minute * 100 + first->email.r_date.second;
    uint64_t date2 = second->email.r_date.year * 10000000000 + second->email.r_date.month * 100000000 + second->email.r_date.day * 1000000 + second->email.r_date.hour * 10000 + second->email.r_date.minute * 100 + second->email.r_date.second;

    if(date1 < date2) {

        // Run the function recursively until the base condition is true
        // then go up and link the addresses
        first->next = merge_ascending(first->next, second);
        return first;

    } else {

        // The same thing as before
        second->next = merge_ascending(second->next, first);
        return second;
    }
}

// Make each node to be sorted
inbox* sort_by_date_asc(inbox *head) {

    // Base condition to quit the recursivety
    if(head == NULL || head->next == NULL) return head;

    // A variable that take the second half address
    inbox *second = split(head);

    head = sort_by_date_asc(head);
    second = sort_by_date_asc(second);

    return merge_ascending(head, second);
}

// Do the same thing as above but in descending order

// Sort the linked list as desending order
inbox* merge_descending(inbox *first, inbox *second) {

      // Base condition to quit the recursivety
      if(first == NULL) return second;
      if(second == NULL) return first;

      // Make the date into one variable
      uint64_t date1 = first->email.r_date.year * 10000000000 + first->email.r_date.month * 100000000 + first->email.r_date.day * 1000000 + first->email.r_date.hour * 10000 + first->email.r_date.minute * 100 + first->email.r_date.second;
      uint64_t date2 = second->email.r_date.year * 10000000000 + second->email.r_date.month * 100000000 + second->email.r_date.day * 1000000 + second->email.r_date.hour * 10000 + second->email.r_date.minute * 100 + second->email.r_date.second;

      if(date1 >= date2) {
          // Run the function recursively until the base condition is true
          // then go up and link the addresses
          first->next = merge_descending(first->next, second);
          return first;

      } else {

          // The same thing as before
          second->next = merge_descending(second->next, first);

          return second;
      }
  }

// Make each node to be sorted
inbox* sort_by_date_desc(inbox *head) {

      // Base condition to quit the recursivety
      if(head == NULL || head->next == NULL) return head;

      // A variable that take the second half address
      inbox *second = split(head);

      head = sort_by_date_desc(head);
      second = sort_by_date_desc(second);

      return merge_descending(head, second);
 }
