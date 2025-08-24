#include <stdio.h>/*printf()*/
#include <stdlib.h>/*malloc()*/
#include <string.h>/*memcpy()*/
#include <assert.h>/*assert()*/
#include <unistd.h>/*sleep*/

#include "scheduler.h"


#define SUCCESS 0
#define FAIL 1

#define TRUE 1
#define FALSE 0

#define CONTINUE_RUN 0 /*0 is off, 1 is on */
#define STOP_RUN 1 /*0 is off, 1 is on */

#define EMPTY_QUEUE 1
#define UNQUEUE_FAILD 2
#define FLAG_ON 3


struct scheduler
{
	priority_queue_t *queue;
	task_t *task;
	int flag;
};


static int MatchUID(const void *task1, const void *uid1)
{
	assert( NULL != task1 );
	assert( NULL != uid1 );

	
	
	return UIDIsSame( TaskGetUid((task_t*)task1), *(ilrd_uid_t*)uid1 );
	
}



/*-----------------------------------TaskCreate-------------------------------*/


scheduler_t *SchedulerCreate()
{
	
	scheduler_t *new_scheduler = (scheduler_t*)malloc(sizeof(scheduler_t));
	
	if( NULL == new_scheduler )
	{
		return NULL;
	}
	
	new_scheduler -> queue = PriorityQueueCreate(TaskCmp);
	
	if( NULL == new_scheduler -> queue )
	{
		free(new_scheduler);
		return NULL;
	}
	
	new_scheduler -> task = NULL;
	
	new_scheduler -> flag = CONTINUE_RUN; 
	
	return new_scheduler;
	
}


/*--------------------------------SchedulerDestroy-------------------------------*/



void SchedulerDestroy(scheduler_t *scheduler)
{
	
	assert( NULL != scheduler )	;

	SchedulerClear(scheduler);
	
	
	if(NULL != scheduler -> task)
    {
        TaskDestroy(scheduler -> task);
        scheduler -> task = NULL;
    }
	
	
    
	PriorityQueueDestroy( scheduler -> queue );
	scheduler -> queue = NULL;
	
	
	free( scheduler );
	
}



/*-------------------------------SchedulerAddTask-------------------------------*/


ilrd_uid_t SchedulerAddTask(scheduler_t *scheduler, size_t time_interval, int(*task_func)(void *param), void *param)
{

	task_t *new_task = NULL;

	assert( NULL != scheduler );
	assert( NULL != task_func );
	
	new_task = TaskCreate(time_interval, task_func, param);
	
	if( NULL == new_task )
	{
		return g_BadUid;
	}
	
	if( FAIL == PriorityQueueEnqueue(scheduler -> queue, new_task) )
	{
		return g_BadUid;
	}
	
	return TaskGetUid(new_task);
	
}



/*---------------------------------SchedulerSize-------------------------------*/

size_t SchedulerSize(scheduler_t *scheduler)
{
	assert( NULL != scheduler );
	
	if( NULL != scheduler -> task )
	{
		return (PriorityQueueSize( scheduler -> queue ) + 1 ); 
	}
	
	return PriorityQueueSize( scheduler -> queue );
}


/*---------------------------------SchedulerIsEmpty------------------------------*/


int SchedulerIsEmpty(scheduler_t *scheduler)
{
	assert( NULL != scheduler );
	
	return (PriorityQueueIsEmpty(scheduler -> queue) && (NULL == scheduler-> task));
}


/*---------------------------------SchedulerClear-------------------------------*/



void SchedulerClear(scheduler_t *scheduler)
{
	assert( NULL != scheduler );
	
	while( FALSE == PriorityQueueIsEmpty(scheduler -> queue))
    {
         TaskDestroy(PriorityQueueDequeue(scheduler -> queue));
    }
    
    if(NULL != scheduler -> task)
    {
        scheduler -> flag = 2;
    }
	
}


/*-----------------------------SchedulerRemoveTask-------------------------------*/



int SchedulerRemoveTask(scheduler_t *scheduler, ilrd_uid_t uid)
{
	
	task_t *task_to_free = NULL;
	
	assert( NULL != scheduler );
	
	task_to_free = (task_t*)PriorityQueueErase( scheduler -> queue, MatchUID , &uid );
	
	if( NULL == task_to_free )
	{
		return FAIL;
	}
	
	TaskDestroy(task_to_free);
	
	return SUCCESS;
	
}


/*-----------------------------SchedulerStop-------------------------------*/


void SchedulerStop(scheduler_t *scheduler)
{
	
	assert( NULL != scheduler );
	
	scheduler -> flag = 1; /*the flag: 0 is off, 1 is on */
	
}


/*-----------------------------SchedulerRun-------------------------------*/

/*1 is empty scheduler queue*/
/*2 is euqueue is faild*/
/*3 is for flag is changed*/

int SchedulerRun(scheduler_t *scheduler)
{
	
	time_t time_left_to_sleep;
	int task_run_res = 0;
	assert( NULL != scheduler );
	
	
	scheduler -> flag = 0;
	
	while(STOP_RUN != scheduler -> flag)
	{
		
		if( TRUE == SchedulerIsEmpty(scheduler))
		{
			return EMPTY_QUEUE; /*1 is empty scheduler queue*/
		}
		
		scheduler -> task = PriorityQueueDequeue(scheduler -> queue);
		
		time_left_to_sleep = TaskGetExeTime(scheduler -> task) - time(NULL);
		
		while( 0 < time_left_to_sleep )
		{
			sleep(time_left_to_sleep);
			time_left_to_sleep = TaskGetExeTime(scheduler -> task) - time(NULL);
		}
		
		task_run_res = TaskRun(scheduler -> task);
		
		if( SUCCESS != task_run_res || 2 == scheduler -> flag )
		{
			TaskDestroy(scheduler -> task);
			scheduler -> task = NULL;
		}
		else
		{			
			TaskUpdateTimeToRun(scheduler -> task);
			
			if( SUCCESS != PriorityQueueEnqueue(scheduler -> queue, scheduler -> task) )
			{
				TaskDestroy(scheduler -> task);
				scheduler -> task = NULL;
				return UNQUEUE_FAILD; /*2 euqueue is faild*/
			}
		}
	}
	
	return FLAG_ON; /*3 for flag is on*/
	
	
}



