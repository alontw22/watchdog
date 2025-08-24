

#include <stdio.h> /*printf()*/
#include <stdlib.h>/*malloc*/
#include <assert.h>/*assert*/
#include "sorted_list.h" /*mine*/

#define TRUE 1
#define FALSE 0


struct sorted_list /*only in c file*/
{
    dll_t *list;
    int(*cmp)(const void*, const void*);
};/*sorted_list*/

typedef struct cmp_func
{
	int(*cmp)(const void*, const void*);
	void *data;
}cmp_func_t;


/*-------------------SortedLinkedListCreate---------------------------*/


sorted_list_t *SortedLinkedListCreate(int(*cmp)(const void* data1, const void* data2))
{

	sorted_list_t *new_list = NULL;
	
	assert( NULL != cmp );
	
	new_list = (sorted_list_t*)malloc(sizeof(sorted_list_t));
	
	if( NULL == new_list )
	{
		return NULL;
	}
	
	
	new_list -> list = DoublyLinkedListCreate();
	
	if( NULL == new_list -> list )
	{
		free(new_list);
		return NULL;
	}
	
	new_list -> cmp = cmp;
	
	
	return new_list;
	
}

/*---------------------SortedLinkedListBegin--------------------------------*/


sorted_list_iterator_t SortedLinkedListBegin(const sorted_list_t *list)
{
	
	sorted_list_iterator_t converted_iterator;
	
	assert( NULL != list );
	
	converted_iterator.doubly_iter = DoublyLinkedListBegin(list -> list);
	
	#ifndef NDEBUG
	converted_iterator.list = (sorted_list_t*)list;
	#endif

	return converted_iterator;
	
}


/*--------------------SortedLinkedListEnd-----------------------------------*/


sorted_list_iterator_t SortedLinkedListEnd(const sorted_list_t *list)
{
	
	sorted_list_iterator_t converted_iterator;
	
	assert( NULL != list );
	
	converted_iterator.doubly_iter = DoublyLinkedListEnd( list -> list);
	
	#ifndef NDEBUG
	converted_iterator.list = (sorted_list_t*)list;
	#endif

	return converted_iterator;
	
	
}


/*---------------------SortedLinkedListNext----------------------------------*/


sorted_list_iterator_t SortedLinkedListNext(const sorted_list_iterator_t iterator)
{
	sorted_list_iterator_t sorted_next_iterator;
	
	#ifndef NDEBUG
	sorted_next_iterator.list = iterator.list;
	#endif
	
	sorted_next_iterator.doubly_iter = DoublyLinkedListNext( iterator.doubly_iter );
	
	return sorted_next_iterator;
}



/*---------------------SortedLinkedListPrev---------------------------------*/



sorted_list_iterator_t SortedLinkedListPrev(const sorted_list_iterator_t iterator)
{
	sorted_list_iterator_t sorted_prev_iterator;
	
	#ifndef NDEBUG
	sorted_prev_iterator.list = iterator.list;
	#endif
	
	sorted_prev_iterator.doubly_iter = DoublyLinkedListPrev( iterator.doubly_iter );
	
	return sorted_prev_iterator;
}

/*--------------------------SortedLinkedListDestroy------------------------------*/



void SortedLinkedListDestroy(sorted_list_t *list)
{
	
	assert( NULL != list );
	
	DoublyLinkedListDestroy( list -> list );
	
	list -> list = NULL;
	
	free(list);
	
}


/*---------------------SortedLinkedListSize------------------------------*/


size_t SortedLinkedListSize(const sorted_list_t *list)
{
	
	assert( NULL != list );
	
	return DoublyLinkedListSize( list -> list );
	
}


/*---------------------SortedLinkedListIsEmpty---------------------------------*/

int SortedLinkedListIsEmpty(const sorted_list_t *list)
{
	
	assert( NULL != list );
	
	return DoublyLinkedListIsEmpty(list -> list);
}


/*----------------------SortedLinkedListGetData--------------------------------*/


void *SortedLinkedListGetData(const sorted_list_iterator_t iterator)
{
	return DoublyLinkedListGetData(iterator.doubly_iter);
}


/*---------------------------SortedLinkedListRemove------------------------------*/


sorted_list_iterator_t SortedLinkedListRemove(sorted_list_iterator_t iterator)
{
	
	sorted_list_iterator_t sorted_next_iterator;
	
	#ifndef NDEBUG
	sorted_next_iterator.list = iterator.list;
	#endif
	
	sorted_next_iterator.doubly_iter = DoublyLinkedListRemove(iterator.doubly_iter);
	
	return sorted_next_iterator;
	
}



/*-----------------------SortedLinkedListPopBack-------------------------------*/

void *SortedLinkedListPopBack(sorted_list_t *list)
{

	assert( NULL != list );

	return DoublyLinkedListPopBack(list -> list);
}

/*----------------------SortedLinkedListPopFront------------------------------*/

void *SortedLinkedListPopFront(sorted_list_t *list)
{
	assert( NULL != list );

	return DoublyLinkedListPopFront(list -> list);
}



/*--------------------------------IsBigger----------------------------------*/

static int IsBigger(const void *data1, const void *strct_cmp )
{
	cmp_func_t *cmp_strct = (cmp_func_t*)strct_cmp;
	
	if( 0 < cmp_strct -> cmp(data1,cmp_strct -> data) )
	{
		return TRUE;
	}
	
	return FALSE;
	
}

/*--------------------SortedLinkedListInsert---------------------------*/


sorted_list_iterator_t SortedLinkedListInsert(sorted_list_t *list, void *data)
{
	
	sorted_list_iterator_t place;
	sorted_list_iterator_t res;
	
	cmp_func_t cmp_strct;
	
	assert( NULL != list );
	
	cmp_strct.data = data;
	cmp_strct.cmp = list -> cmp;
	
	
	place = SortedLinkedListFindIf(SortedLinkedListBegin(list), SortedLinkedListEnd(list), IsBigger, &cmp_strct);
		
	res.doubly_iter = DoublyLinkedListInsertBefore(place.doubly_iter, data);
	
	#ifndef NDEBUG
	res.list = list;
	#endif
	
	return res;
	
}


/*--------------------SortedLinkedListFindIf-----------------------------*/

sorted_list_iterator_t SortedLinkedListFindIf(sorted_list_iterator_t from, sorted_list_iterator_t to, int(*match_func)(const void *data, const void *param),const void *param)
{

	sorted_list_iterator_t res;
	
	#ifndef NDEBUG
	res.list = from.list;
	assert( from.list == to.list );
	#endif
	
	res.doubly_iter = DoublyLinkedListFind(from.doubly_iter, to.doubly_iter, match_func, param);
	
	return res;
	
}

/*-----------------------SortedLinkedListForEach---------------------------------*/



int SortedLinkedListForEach(sorted_list_iterator_t from, sorted_list_iterator_t to, int (*action_func)(void *data, void *param), void *param)
{

	assert( NULL != action_func );

	#ifndef NDEBUG
	assert( from.list == to.list );
	#endif

	return DoublyLinkedListForEach(from.doubly_iter, to.doubly_iter, action_func , param);
}


/*--------------------------------IsEqual----------------------------------*/


static int IsEqual(const void *data1, const void *strct_cmp )
{
	cmp_func_t *cmp_strct = (cmp_func_t*)strct_cmp;
	
	if( 0 == cmp_strct -> cmp(data1,cmp_strct -> data) )
	{
		return TRUE;
	}
	
	return FALSE;
	
}


/*---------------------SortedLinkedListFind----------------------------------*/


sorted_list_iterator_t SortedLinkedListFind(sorted_list_t *list,sorted_list_iterator_t from, sorted_list_iterator_t to, const void *data)
{
	
	sorted_list_iterator_t res;
	cmp_func_t cmp_strct;
	
	assert( NULL != list );
	
	#ifndef NDEBUG
	res.list = list;
	assert( from.list == to.list );
	assert( from.list = list );
	#endif
	
	cmp_strct.data = (void*)data;
	cmp_strct.cmp = list -> cmp;

	res.doubly_iter = DoublyLinkedListFind(from.doubly_iter, to.doubly_iter,IsEqual , &cmp_strct);
	
	return res;
	
}

/*-------------------------SortedLinkedLisSameIter--------------------------------*/


int SortedLinkedLisSameIter(const sorted_list_iterator_t iterator1, const sorted_list_iterator_t iterator2)
{
	
	return DoublyLinkedLisSameIter(iterator1.doubly_iter, iterator2.doubly_iter );
}

/*-----------------------SortedLinkedListMerge--------------------------------*/


void SortedLinkedListMerge(sorted_list_t *dest, sorted_list_t *src)
{
	
	sorted_list_iterator_t to;
    sorted_list_iterator_t from;
    sorted_list_iterator_t where;
    
    cmp_func_t cmp_if;
    
    assert( NULL != dest);
    assert( NULL != src);
    
    cmp_if.cmp = dest -> cmp;
    
    where = SortedLinkedListBegin(dest);
    
    while(SortedLinkedListSize(src) > 0)
    {
        from = SortedLinkedListBegin(src);
        
        to = SortedLinkedListNext(from);
        
        cmp_if.data = SortedLinkedListGetData(from);/* store the value of the beginning of src that we are loooking for bigger then it in dest*/
        
        where = SortedLinkedListFindIf(where, SortedLinkedListEnd(dest), IsBigger, &cmp_if);   /* search for value bigger than cmp_if.data (begginning of src) */
        
        DoublyLinkedListSplice(where.doubly_iter, from.doubly_iter, to.doubly_iter);
    }
	
	
}


/*---------------------PrintSortedList----------------------------*/

/*
void PrintSortedList(const sorted_list_t *list)
{
	PrintDoubly(list -> list);
}
*/



