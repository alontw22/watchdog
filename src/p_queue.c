

#include <stdio.h>/*printf()*/
#include <stdlib.h>/*malloc()*/
#include <assert.h>/*assert()*/
#include "p_queue.h"
#include "sorted_list.h"

#define TRUE 1
#define FALSE 0

#define SUCCESS 0
#define FAIL 1

struct priority_queue
{
	sorted_list_t *list;
	int(*cmp)(const void *, const void *);
};


priority_queue_t *PriorityQueueCreate(int(*cmp)(const void* data1, const void* data2))
{
	
	priority_queue_t *new_queue = NULL;
	
	assert( NULL != cmp );
	
	new_queue = (priority_queue_t*)malloc(sizeof(priority_queue_t));
	
	if( NULL == new_queue )
	{
		return NULL;
	}
	
	
	new_queue -> list = SortedLinkedListCreate(cmp);
	
	if( NULL == new_queue -> list )
	{
		free(new_queue);
		return NULL;
	}
	
	new_queue -> cmp = cmp;
	
	
	return new_queue;
	
}



void PriorityQueueDestroy(priority_queue_t *queue)
{
	
	assert( NULL != queue );
	
	SortedLinkedListDestroy(queue -> list);
	
	queue -> list = NULL;
	
	free(queue);
	
}

int PriorityQueueEnqueue(priority_queue_t *queue, void *data)
{
	assert( NULL != queue );
	
	/*check if equal to end (dummy))*/
	
	if( SortedLinkedLisSameIter(SortedLinkedListInsert( queue -> list, data ), SortedLinkedListEnd(queue -> list) ) )
	{
		return FAIL;
	}
	
	return SUCCESS;
}

void *PriorityQueueDequeue(priority_queue_t *queue)
{
	
	assert( NULL != queue );
	
	return SortedLinkedListPopFront( queue -> list );
}


size_t PriorityQueueSize(const priority_queue_t *queue)
{
	
	assert( NULL != queue );
	
	return SortedLinkedListSize( queue -> list );
	
}

int PriorityQueueIsEmpty(const priority_queue_t *queue)
{
	
	assert( NULL != queue );
	
	return SortedLinkedListIsEmpty( queue -> list );
	
}

void PriorityQueueClear(priority_queue_t *queue)
{
	
	size_t size, count = 0;
	
	assert( NULL != queue );
	
	size = PriorityQueueSize(queue);
	
	while( count < size  )
	{
		SortedLinkedListPopBack( queue -> list );
		++count;
	}
	
}

void *PriorityQueuePeek(const priority_queue_t *queue)
{
	
	sorted_list_iterator_t last_valid;
	
	assert( NULL != queue );
	
	last_valid = SortedLinkedListBegin( queue -> list );

	return SortedLinkedListGetData( last_valid );
}


void *PriorityQueueErase(priority_queue_t *queue, int (*match_func)(const void *data, const void *param), const void *param)
{
	sorted_list_iterator_t remove_iter;
	void *temp_data;
	
	assert( NULL != queue );
	
	remove_iter = SortedLinkedListFindIf( SortedLinkedListBegin(queue -> list), SortedLinkedListEnd( queue -> list ), match_func, param );
	
	
	if(SortedLinkedLisSameIter(remove_iter,SortedLinkedListEnd( queue -> list ) ) )
	{
		return NULL;
	}
	
	temp_data = SortedLinkedListGetData(remove_iter);
	
	SortedLinkedListRemove(remove_iter);
	
	return temp_data;
	
}

/*
void PrintQueue(priority_queue_t *queue)
{
    sorted_list_iterator_t temp; 
    assert(NULL != queue);
    
    temp =  SortedLinkedListBegin(queue -> list);
    while(NULL != SortedLinkedListGetData(temp))
    {
        printf("%d -> ",*(int *) SortedLinkedListGetData(temp));
        temp = SortedLinkedListNext(temp);
    }
    printf("NULL");
    printf("\n");
}
*/







