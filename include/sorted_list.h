	
#ifndef SORTED_LINKED_LIST_H
#define SORTED_LINKED_LIST_H

#include "doubly_linked_list.h" /*mine */


typedef struct sorted_list sorted_list_t; /*in the header- list*/
typedef struct sorted_list_iterator  sorted_list_iterator_t; /*in the header*/


struct sorted_list_iterator 
{
    dll_iterator_t doubly_iter;
    #ifndef NDEBUG
    sorted_list_t *list;/*gdb*/
    #endif
    
};/*sdll_t_node*/

/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListCreate
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Create a new sorted list that maintains its elements in non-decreasing order
 *   according to the user-provided comparator.
 *
 * ARGUMENTS:
 *   cmp - comparator function: returns <0 if data1 < data2, 0 if equal, >0 if data1 > data2.
 *
 * RETURN:
 *   Pointer to a newly allocated sorted list on success, NULL on allocation failure.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/
sorted_list_t *SortedLinkedListCreate(int(*cmp)(const void* data1, const void* data2));





/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListDestroy
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Destroy the list and free all associated resources. Does NOT free user data.
 *
 * ARGUMENTS:
 *   list - the list to destroy (must not be NULL).
 *
 * RETURN:
 *   None.
 *
 * COMPLEXITY:
 *   O(n)
 *--------------------------------------------------------------------------------------------------------*/

void SortedLinkedListDestroy(sorted_list_t *list);





/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListIsEmpty
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Check whether the list is empty.
 *
 * ARGUMENTS:
 *   list - the list to query (must not be NULL).
 *
 * RETURN:
 *   1 if empty, 0 otherwise.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/

int SortedLinkedListIsEmpty(const sorted_list_t *list);





/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListBegin
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Get an iterator to the first element (the first valid node; not the end/dummy).
 *
 * ARGUMENTS:
 *   list - the list to query (must not be NULL).
 *
 * RETURN:
 *   Iterator to the first element. If the list is empty, returns SortedLinkedListEnd(list).
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/


sorted_list_iterator_t SortedLinkedListBegin(const sorted_list_t *list); /*return first validy iterator (not dummy)*/



/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListSize
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Get the number of elements in the list.
 *
 * ARGUMENTS:
 *   list - the list to query (must not be NULL).
 *
 * RETURN:
 *   The element count.
 *
 * COMPLEXITY:
 *   O(n)
 *--------------------------------------------------------------------------------------------------------*/


size_t SortedLinkedListSize(const sorted_list_t *list);/*call for each*/




/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListEnd
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Get the end iterator (one past the last element; the dummy).
 *
 * ARGUMENTS:
 *   list - the list to query (must not be NULL).
 *
 * RETURN:
 *   Iterator to the end sentinel.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/

sorted_list_iterator_t SortedLinkedListEnd(const sorted_list_t *list); 







/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListNext
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Advance the iterator to the next element.
 *
 * ARGUMENTS:
 *   iterator - current iterator (must be valid).
 *
 * RETURN:
 *   Iterator to the next node.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/


sorted_list_iterator_t SortedLinkedListNext(const sorted_list_iterator_t iterator);






/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListPrev
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Move the iterator to the previous element.
 *
 * ARGUMENTS:
 *   iterator - current iterator (must be valid).
 *
 * RETURN:
 *   Iterator to the previous node.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/


sorted_list_iterator_t SortedLinkedListPrev(const sorted_list_iterator_t iterator);




/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListInsert
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Insert a new element into the list, keeping the list order according to the comparator.
 *   New data is inserted BEFORE the first element that compares greater than it.
 *
 * ARGUMENTS:
 *   list - the target list (must not be NULL).
 *   data - user data pointer to store.
 *
 * RETURN:
 *   Iterator to the newly inserted node.
 *
 * COMPLEXITY:
 *   O(n) to find the position, O(1) to link at that position.
 *--------------------------------------------------------------------------------------------------------*/

sorted_list_iterator_t SortedLinkedListInsert(sorted_list_t *list, void *data);

/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListForEach
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Apply an action function to each element in the half-open range [from, to).
 *   Iteration stops early if action_func returns non-zero; that value is then returned.
 *
 * ARGUMENTS:
 *   from        - iterator to the first element in range (inclusive).
 *   to          - iterator to the end of range (exclusive).
 *   action_func - function to apply: int func(void *data, void *param)
 *   param       - user context passed to action_func.
 *
 * RETURN:
 *   0 if all applications succeeded, or the first non-zero value returned by action_func.
 *
 * COMPLEXITY:
 *   O(k), where k is the number of elements visited.

int SortedLinkedListForEach(sorted_list_iterator_t from, sorted_list_iterator_t to, int (*action_func)(void *data, void *param), void *param);





/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedLisSameIter
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Compare two iterators for equality (point to the same node).
 *
 * ARGUMENTS:
 *   iterator1, iterator2 - iterators to compare.
 *
 * RETURN:
 *   1 if both iterators refer to the same node, 0 otherwise.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/


int SortedLinkedLisSameIter(const sorted_list_iterator_t iterator1,const sorted_list_iterator_t iterator2);


/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListGetData
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Get the user data stored at the given iterator.
 *
 * ARGUMENTS:
 *   iterator - iterator referring to a valid node (not end).
 *
 * RETURN:
 *   Pointer to the stored user data.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/


void *SortedLinkedListGetData(const sorted_list_iterator_t iterator);

/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListRemove
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Remove the node referenced by the iterator from the list.
 *
 * ARGUMENTS:
 *   iterator - iterator to the node to remove (must be valid; not end).
 *
 * RETURN:
 *   Iterator to the node that followed the removed node (i.e., the next node).
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/

sorted_list_iterator_t SortedLinkedListRemove(sorted_list_iterator_t iterator); /*return the next node*/


/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListPopBack
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Remove and return the data stored in the last element of the list.
 *
 * ARGUMENTS:
 *   list - the list (must not be NULL and must not be empty).
 *
 * RETURN:
 *   Pointer to the user data removed from the back.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/

void *SortedLinkedListPopBack(sorted_list_t *list);



/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListPopFront
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Remove and return the data stored in the first element of the list.
 *
 * ARGUMENTS:
 *   list - the list (must not be NULL and must not be empty).
 *
 * RETURN:
 *   Pointer to the user data removed from the front.
 *
 * COMPLEXITY:
 *   O(1)
 *--------------------------------------------------------------------------------------------------------*/

void *SortedLinkedListPopFront(sorted_list_t *list);




/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListFindIf
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Find the first element in the half-open range [from, to) that matches a predicate.
 *
 * ARGUMENTS:
 *   from       - iterator to the first element in range (inclusive).
 *   to         - iterator to the end of range (exclusive).
 *   match_func - predicate: int match(const void *data, const void *param). Return non-zero to match.
 *   param      - user context passed to match_func.
 *
 * RETURN:
 *   Iterator to the first matching node, or 'to' if none matched.
 *
 * COMPLEXITY:
 *   O(k), where k is the number of elements examined.
 *--------------------------------------------------------------------------------------------------------*/

sorted_list_iterator_t SortedLinkedListFindIf(sorted_list_iterator_t from, sorted_list_iterator_t to, int(*match_func)(const void *data, const void *param),const void *param); 										





/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListMerge
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Merge all elements from 'src' into 'dest', preserving sorted order. After the call,
 *   'src' becomes empty. Both lists must be sorted by the same comparator.
 *
 * ARGUMENTS:
 *   dest - destination sorted list (must not be NULL).
 *   src  - source sorted list (must not be NULL).
 *
 * RETURN:
 *   None.
 *
 * COMPLEXITY:
 *   O(N + M), where N = size(dest), M = size(src).
 *--------------------------------------------------------------------------------------------------------*/



void SortedLinkedListMerge(sorted_list_t *dest, sorted_list_t *src);/*reuse splice*/


/*---------------------------------------------------------------------------------------------------------
 * SortedLinkedListFind
 * --------------------------------------------------------------------------------------------------------
 * DESCRIPTION:
 *   Find the first element in the half-open range [from, to) that is equal to 'data'
 *   under the list's comparator (i.e., cmp(node_data, data) == 0).
 *
 * ARGUMENTS:
 *   list - the list (must not be NULL).
 *   from - iterator to the first element in range (inclusive).
 *   to   - iterator to the end of range (exclusive).
 *   data - user data to search for.
 *
 * RETURN:
 *   Iterator to the first matching node, or 'to' if not found.
 *
 * COMPLEXITY:
 *   O(k), where k is the number of elements examined.
 *--------------------------------------------------------------------------------------------------------*/

sorted_list_iterator_t SortedLinkedListFind(sorted_list_t *list,sorted_list_iterator_t from, sorted_list_iterator_t to, const void *data); 	


/*

void PrintSortedList(const sorted_list_t *list);

*/

#endif /*SORTED_LINKED_LIST_H*/
















