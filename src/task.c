
#include <stdlib.h>/* malloc, free*/
#include <assert.h>/*assert*/
#include "task.h"/*private*/

#define TRUE 1
#define FALSE 0


struct task
{
	ilrd_uid_t uid;
	time_t time_exe;		
	size_t time_interval; /* how much time the action takes */
	int(*task_func)(void *param);
	void *param;
};



task_t *TaskCreate(size_t time_interval, int(*task_func)(void *param), void *param)
{
	
	task_t *new_task = NULL;
	
	assert( NULL != task_func );
	
	new_task = (task_t*)malloc(sizeof(task_t));
	
	if( NULL == new_task )
	{
		return NULL;
	}
	
	new_task -> uid = UIDCreate();
	
	if( TRUE == UIDIsSame( new_task -> uid, g_BadUid ) )
	{
		free( new_task );
		return NULL;
	}
	
	new_task -> time_interval = time_interval; 
	
	TaskUpdateTimeToRun(new_task); /* when the action happans for the first time, and then do it for interval time every time */
	
	new_task -> task_func = task_func;
	
	new_task -> param = param;
	
	return new_task;
	
}

void TaskDestroy(task_t *task)
{
	
	assert( NULL != task );

	free(task);
}


int TaskRun(task_t *task)
{
	assert( NULL != task );
	
	return task -> task_func( task -> param );
	
}


time_t TaskGetExeTime(const task_t *task)
{
	assert( NULL != task );
	
	return task -> time_exe;
}


void TaskUpdateTimeToRun(task_t *task)
{
	assert( NULL != task );
	
	task -> time_exe = time(NULL) + (task -> time_interval);
	
}

ilrd_uid_t TaskGetUid(const task_t *task)
{
	assert( NULL != task );
	
	return task -> uid;
}



int TaskCmp(const void *task1, const void *task2)
{

	task_t *t1 = NULL;
	task_t *t2 = NULL;

	assert( NULL != task1 );
	assert( NULL != task2 );
	
	t1 = (task_t*)task1;
	t2 = (task_t*)task2;
	
	return  (t1 -> time_exe) - (t2 -> time_exe);
}



