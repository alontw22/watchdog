#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include <stddef.h> /*size_t*/



typedef struct priority_queue priority_queue_t;


/*************************************************************************************************************************
DESCRIPTION: allocate and create  a new  p_queue
	
ARGUMENTS:

cmp - a pointer to func, and by that func the queue will be sorted
	
RETURN VALUE: pointer to the new sorted queue.
	
	
complexity: O(1)
***********************************************************************************************************/
priority_queue_t *PriorityQueueCreate(int(*cmp)(const void* data1, const void* data2));



/*************************************************************************************************************************
DESCRIPTION: destroy and frees all the memory of the elements in the queue including the queue.
	
ARGUMENTS:

queue - pointer to the queue that will be destroyed
	
RETURN VALUE: non
	
complexity : O(n)
************************************************************************************************************************/
void PriorityQueueDestroy(priority_queue_t *queue);


/*************************************************************************************************************************
DESCRIPTION: add an element to the queue in the correct place.
	
ARGUMENTS:

queue - the queue that the elemt will be add to.
	
RETURN VALUE: 0 for success, 1 for fail.
	
complexity : best case: O(1), worst case: O(n)
***********************************************************************************************************/
int PriorityQueueEnqueue(priority_queue_t *queue, void *data);


/*************************************************************************************************************************
DESCRIPTION: pop the element from the top of the queue.
	
ARGUMENTS:

queue - the queue that the element will be poped off to.
	
RETURN VALUE: the value of the element.
	
complexity : O(1)
***********************************************************************************************************/
void *PriorityQueueDequeue(priority_queue_t *queue);


/*************************************************************************************************************************
DESCRIPTION: return the size of the queue.
	
ARGUMENTS: 

queue - the queue that his size will be returned.
	
RETURN VALUE: the size of the queue.
	
complexity : O(n)
***********************************************************************************************************/
size_t PriorityQueueSize(const priority_queue_t *queue);


/*************************************************************************************************************************
DESCRIPTION: checks if the queue is empty.
	
ARGUMENTS:

queue - the queue that will be checked.
	
RETURN VALUE: 1 for true, 0 for false.
	
complexity : O(n)
***********************************************************************************************************/
int PriorityQueueIsEmpty(const priority_queue_t *queue); 



/*************************************************************************************************************************
DESCRIPTION: the function deletes all the elements (iterators) in the queue.
	
ARGUMENTS:

queue - the queue that all his elelments will be delete
	
RETURN VALUE: non.
	
complexity : O(n)
***********************************************************************************************************/
void PriorityQueueClear(priority_queue_t *queue);


/*************************************************************************************************************************
DESCRIPTION: the function delete the elelment in the queue that equal to the data that the user passed.
	
ARGUMENTS:

queue  - the queue that his element  will be deleted.
match func - match func that the user pass that return 1 if true, 0 if false
	
RETURN VALUE: if found, return the data from the deleted element, if not, return NULL.
	
complexity : best case: O(1), worst case: O(n)
***********************************************************************************************************/

void *PriorityQueueErase(priority_queue_t *queue, int (*match_func)(const void *data, const void *param), const void *param);




/*************************************************************************************************************************
DESCRIPTION: returns the value of the first element.
	
ARGUMENTS

queue - the queue that the data from first element will be taken.
	
RETURN VALUE: data from the first element.
	
complexity : O(1)
***************************************************************************************************************************/
void *PriorityQueuePeek(const priority_queue_t *queue);



/*************************************************************************************************************************
DESCRIPTION: print the queue
	
ARGUMENTS

queue -the queue that will be printed
	
RETURN VALUE: non
	
complexity : O(n)
***************************************************************************************************************************/



void PrintQueue(priority_queue_t *queue);




#endif /*PRIORITY_QUEUE_H*/







