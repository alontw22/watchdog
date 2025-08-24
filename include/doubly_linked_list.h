
#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include <stddef.h>

typedef struct doubly_linked_list dll_t; 				/*in the header*/
typedef struct doubly_linked_list_node* dll_iterator_t; /*in the header*/





/*
functionality: create new list 
arguments: non
complexity:O(1)
return: pointer to new_list
*/

dll_t *DoublyLinkedListCreate();



/*
functionality: destroy list and free all
arguments: list
complexity:O(n)
return: non
*/


void DoublyLinkedListDestroy(dll_t *list);

/*
functionality:check if list is empty
arguments: list
complexity:O(n)
return: bool, 1 for empty. 0 if not.
*/

int DoublyLinkedListIsEmpty(const dll_t *list);

/*
functionality: return the head of the list
arguments: list
complexity:O(1)
return: pointer to the head of list*/


dll_iterator_t DoublyLinkedListBegin(const dll_t *list); /*return first validy iterator (not dummy)*/



/*
functionality:count the number of itertors 
arguments: list
complexity:O(n)
return: list size(not include dummies)
*/


size_t DoublyLinkedListSize(const dll_t *list);


/*
functionality: return the tail iterator
arguments: list
complexity:O(n) 
return:return the tail iterator
*/


dll_iterator_t DoublyLinkedListEnd(const dll_t *list); 

/*
functionality: return pointer to next iterator of given iterator
arguments: iterator
complexity:O(1)
return: return pointer to next iterator of given iterator
*/

dll_iterator_t DoublyLinkedListNext(const dll_iterator_t iterator);



/*
functionality: return pointer previous iterator of given iterator
arguments: iterator
complexity:O(1)
return: return pointer to previous iterator of given iterator
*/


dll_iterator_t DoublyLinkedListPrev(const dll_iterator_t iterator);


/*
functionality: check if two itertors are the same
arguments: two iterators
complexity:O(1)
return:  if thay are the same, return 1. 0 if not
*/

int DoublyLinkedLisSameIter(const dll_iterator_t iterator1,const dll_iterator_t iterator2);


/*
functionality: return the data from given iterator
arguments: iterator
complexity:O(1)
return: data of iterator
*/

void *DoublyLinkedListGetData(const dll_iterator_t iterator);


/*
functionality: insert new iterator before location of given iterator
arguments: iterator , data
complexity:O(1)
return: pointer to new iterator, null if fail.
*/

dll_iterator_t DoublyLinkedListInsertBefore(const dll_iterator_t iterator, void *data);


/*
functionality: insert itertor int the first place of list
arguments: list , data
complexity:O(1)
return: pointer to the new iterator
*/


dll_iterator_t DoublyLinkedListPushFront(dll_t *list, void *data); /*return the new pushed node*/

/*
functionality: insert itertor int the last place of list
arguments: list , data
complexity:O(1)
return: pointer to the new iterator
*/

dll_iterator_t DoublyLinkedListPushBack(dll_t *list, void *data); /*return the new pushed node*/


/*
functionality: removed and free specified iterator
arguments: itertor
complexity:O(1)
return:  next iterator
*/

dll_iterator_t DoublyLinkedListRemove(dll_iterator_t iterator); /*return the next node*/


/*
functionality: remove  last  iterator.
arguments: list 
complexity:O(1)
return: return the data from the removed iterator
*/

void *DoublyLinkedListPopBack(dll_t *list);/*return the data that wasin the poped node */



/*
functionality: remove  first valid  iterator.
arguments: list 
complexity:O(1)
return: return the data from the removed iterator
*/

void *DoublyLinkedListPopFront(dll_t *list);


/*
functionality: run over a range of iterators,  and activate a function 
arguments:from, to, action function , parameter
complexity:O(n)
return: result of action func
*/

int DoublyLinkedListForEach(dll_iterator_t from, dll_iterator_t to, int (*action_func)( void *data, void *param), void *param);


/*
functionality: find a data in a  given range in the list,if found return pointer to the iterator (first that found)
arguments: freom iterator, to iterator, action function, parameter
complexity: O(n)
return: pointer to the iterator which data was found (first that found), return to iterator if not found
*/

dll_iterator_t DoublyLinkedListFind(dll_iterator_t from, dll_iterator_t to, int (*match_func)( const void *data, const void *param), const void *param);


/*
functionality: find all iterator that have the data which given
arguments: from iterator, to iterator, action function, parameter, list to put the result.
complexity: O(n)
return: in new list- all matched itrators
*/

int DoublyLinkedListMultiFind(dll_iterator_t from, dll_iterator_t to, int (*match_func)( void *data, void *param), void *param, dll_t *out_list);


/*
functionality: cut section from : "from iterator"  "to iterator" - include "from", not include "to" in the cut.  paste before "where".  
arguments: from, to, where iterators.
complexity: O(1)
return: pointer to iterator before "where iterator"
*/

dll_iterator_t DoublyLinkedListSplice(dll_iterator_t where, dll_iterator_t from, dll_iterator_t to);


/*
	prints all the list
	arguments: list
	complexity: O(n)
	return: non
*/

/*
void Print(const dll_t *list);
*/

#endif /*DOUBLY_LINKED_LIST_H*/



