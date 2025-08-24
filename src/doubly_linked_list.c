



#include <stdlib.h>/*malloc*/
#include <assert.h>/*assert*/
#include <stdio.h>/*printf()*/
#include "doubly_linked_list.h"

#define TRUE 1
#define FALSE 0

#define SUCCESS 0
#define FAIL 1


typedef struct doubly_linked_list_node dll_node_t;



struct doubly_linked_list_node			  /* dll == doubly linked lised */
{
    void *data;
    struct doubly_linked_list_node *next;
    struct doubly_linked_list_node *prev;
};
    
/*the head and tail are not pointers. this way we downt need to to malloc and free*/
struct doubly_linked_list
{
    dll_node_t head;
    dll_node_t tail;
};


dll_t *DoublyLinkedListCreate()
{
	
	dll_t *new_list = (dll_t*)malloc(sizeof(dll_t));
	
	if( NULL == new_list )
	{
		return NULL;
	}
	
	/*dummy head - start of list*/
	
	new_list -> head.data = NULL;
	new_list -> head.next = &new_list -> tail;
	new_list -> head.prev = NULL;
	
	/*dummy tail - end of list*/
	
	new_list -> tail.data = NULL;
	new_list -> tail.next = NULL;
	new_list -> tail.prev = &new_list -> head;
	
	return new_list;
	
}


/*-----------------------------------------------------------------------------*/

dll_iterator_t DoublyLinkedListBegin(const dll_t *list)
{
	
	assert(NULL != list);

	return list -> head.next;
}

/*-----------------------------------------------------------------------------*/


dll_iterator_t DoublyLinkedListEnd(const dll_t *list)
{
	
	assert( NULL != list );
	
	return (dll_iterator_t)(&(list -> tail));
}

/*-----------------------------------------------------------------------------*/

dll_iterator_t DoublyLinkedListNext(const dll_iterator_t iterator)
{
	assert( NULL != iterator );
	
	return iterator -> next;
}

/*-----------------------------------------------------------------------------*/

dll_iterator_t DoublyLinkedListPrev(const dll_iterator_t iterator)
{
	assert( NULL != iterator );
	
	return iterator -> prev;
}


/*-----------------------------------------------------------------------------*/


int DoublyLinkedLisSameIter(const dll_iterator_t iterator1, const dll_iterator_t iterator2)
{
	assert( NULL != iterator1 );
	assert( NULL != iterator2 );
	
	if( iterator1 == iterator2 )
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
	
}


/*-----------------------------------------------------------------------------*/

void DoublyLinkedListDestroy(dll_t *list)
{
	
	size_t size = 0;
	
	assert( NULL != list );
	
	size = DoublyLinkedListSize(list);
	
	while( 0 != size )
	{
		DoublyLinkedListPopFront(list);
		--size;
	}
	
	free(list);
}

/*-----------------------------------------------------------------------------*/

void *DoublyLinkedListGetData(const dll_iterator_t iterator)
{
	
	assert( NULL != iterator );

	return iterator -> data;
}



/*-----------------------------------------------------------------------------*/



dll_iterator_t DoublyLinkedListInsertBefore(const dll_iterator_t iterator, void *data)
{
	
	dll_iterator_t new_iterator = NULL;
	dll_iterator_t temp_iterator = NULL;
	
	assert( NULL != iterator );
	
	temp_iterator = DoublyLinkedListPrev(iterator);
	
	new_iterator = (dll_iterator_t)malloc(sizeof(dll_node_t));
	
	if( NULL == new_iterator )
	{
		while( NULL != DoublyLinkedListNext(temp_iterator) )
		{
			temp_iterator = DoublyLinkedListNext(temp_iterator);
		}
		return temp_iterator;
	
	}
	
	new_iterator -> data = data;
	new_iterator -> next = iterator;
	new_iterator -> prev = iterator -> prev;
	
	(iterator -> prev) -> next = new_iterator;
	
	iterator -> prev = new_iterator;
	
	
	return new_iterator;
	
}


/*-----------------------------------------------------------------------------*/


dll_iterator_t DoublyLinkedListPushFront(dll_t *list, void *data)
{
	
	assert( NULL != list );

	return DoublyLinkedListInsertBefore(DoublyLinkedListBegin(list), data);
}


/*-----------------------------------------------------------------------------*/

dll_iterator_t DoublyLinkedListPushBack(dll_t *list, void *data)
{
	
	assert( NULL != list );

	return DoublyLinkedListInsertBefore(DoublyLinkedListEnd(list), data);
}


/*-----------------------------------------------------------------------------*/

dll_iterator_t DoublyLinkedListRemove(dll_iterator_t iterator)
{

	dll_iterator_t temp = NULL;
	
	assert( NULL != iterator );
	
	temp = iterator -> next;
	
	(iterator -> prev) -> next = iterator -> next;
	(iterator -> next) -> prev = iterator -> prev;

	free(iterator);
	
	return temp;
	
}


/*-----------------------------------------------------------------------------*/


void *DoublyLinkedListPopBack(dll_t *list)
{
	
	void *data;
	
	assert( NULL != list );

	data = DoublyLinkedListGetData(DoublyLinkedListEnd(list) -> prev);
	
	DoublyLinkedListRemove(DoublyLinkedListEnd(list) -> prev);
	
	return data;
	
}

/*-----------------------------------------------------------------------------*/


void *DoublyLinkedListPopFront(dll_t *list)
{
	void *data;
	
	assert( NULL != list );
	
	data = (DoublyLinkedListBegin(list)) -> data;
	
	DoublyLinkedListRemove(DoublyLinkedListBegin(list));
	
	return data;
}

/*-----------------------------------------------------------------------------*/

static int Count( void *dummy, void *count)
{
	(void)dummy;
	
	assert( NULL != count );
	
	*(size_t*)count += 1;
	
	return 0;
}
 
 
/*-----------------------------------------------------------------------------*/
 
size_t DoublyLinkedListSize(const dll_t *list)
{
	
	size_t size = 0;
	
	assert( NULL != list );
	
	DoublyLinkedListForEach(DoublyLinkedListBegin(list) , DoublyLinkedListEnd(list), &Count, &size);
	
	return size;
}

/*-----------------------------------------------------------------------------*/


int DoublyLinkedListIsEmpty(const dll_t *list)
{
	if( 0 == DoublyLinkedListSize(list) )
	{
		return TRUE;
	}
	
	return FALSE;
}


/*-----------------------------------------------------------------------------*/

int DoublyLinkedListForEach(dll_iterator_t from, dll_iterator_t to, int (*action_func)( void *data, void *param), void *param)
{
	
	dll_iterator_t p = NULL;
	
	int flag = 0;
	
	assert( NULL != from );
	assert( NULL != to );
	assert( NULL != param );
	
	p = from;
	
	while( (p != to) && (0 == flag) )
	{
		flag = action_func(p -> data, param);
		p = p -> next;
	}
	
	return flag;
	
}


/*-----------------------------------------------------------------------------*/


dll_iterator_t DoublyLinkedListFind(dll_iterator_t from, dll_iterator_t to, int (*match_func)( const void *data, const void *param), const void *param)
{
	
	dll_iterator_t p = NULL;
	
	assert( NULL != from );
	assert( NULL != to );
	assert( NULL != param );
	
	p = from;
	
	while( to != p )
	{
		if( TRUE == match_func( p -> data , param) )
		{
			return p;
		}
		
		p = p -> next;
	}
	
	return to;
}


/*-----------------------------------------------------------------------------*/



int DoublyLinkedListMultiFind(dll_iterator_t from, dll_iterator_t to, int (*match_func)( void *data, void *param), void *param, dll_t *out_list)
{

	dll_iterator_t p = NULL;
	
	assert( NULL != from );
	assert( NULL != to );
	assert( NULL != param );
	assert( NULL != out_list );
	
	p = from;
	
	while( to != p )
	{
		if( TRUE == match_func( p -> data , param) )
		{
			if( NULL == DoublyLinkedListPushBack(out_list, param))
			{
				return FAIL;
			}
		}
		p = p -> next;
	}
	
	return SUCCESS;
}


/*-----------------------------------------------------------------------------*/


dll_iterator_t DoublyLinkedListSplice(dll_iterator_t where, dll_iterator_t from, dll_iterator_t to)
{

	dll_node_t *temp = NULL;

	assert( NULL != where );
	assert( NULL != from );
	assert( NULL != to );
	
	temp = where -> prev;
	
	(where -> prev) -> next = from;
	(from -> prev) -> next = to;
	
	(to -> prev) -> next = where;
	where -> prev = to -> prev;
	
	to -> prev = from -> prev;
	from -> prev = temp;
	
	return where -> prev;
	
		
}

/*
void PrintDoubly(const dll_t *list)
{
	
	dll_iterator_t temp = NULL;
	
	assert( NULL != list );
	
	temp = DoublyLinkedListBegin(list);
	
	while( temp != DoublyLinkedListEnd(list) )
	{
		printf("%d, ", *(int*)DoublyLinkedListGetData(temp));
		temp = DoublyLinkedListNext(temp);
	}
	printf("\n\n");

}

*/



