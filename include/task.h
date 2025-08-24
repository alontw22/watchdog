#ifndef TASK_H
#define TASK_H

#include <time.h>
#include <stddef.h>

#include "uid.h"


typedef struct task task_t;



/******************************************************************************************************************************************
                                        				create
*******************************************************************************************************************************************
DESCRIPTION: create a new (allocate memory) task.
	
ARGUMENTS

task_func  - the action func that the task will execute.
	
RETURN VALUE: an address to the new task.
	
complexity: O(1)
*****************************************************************************************************************************************/
task_t *TaskCreate(size_t time_interval, int(*task_func)(void *param), void *param);




/*****************************************************************************************************************************************
                                        				Destroy
******************************************************************************************************************************************
DESCRIPTION: free (destroy) the memory that was allocate to the task.
	
ARGUMENTS:

task - the task that will be deleted.
	
RETURN VALUE: non.
	
complexity : O(1)
****************************************************************************************************************************************/
void TaskDestroy(task_t *task);






/****************************************************************************************************************************************
                                        				Run
*****************************************************************************************************************************************
DESCRIPTION: execute the action func that the task has.
	
ARGUMENTS:

task - the task that the action task will be taken from.
	
RETURN VALUE: 0 for success, 1 for faild.
	
complexity : O(1).
****************************************************************************************************************************************/
int TaskRun(task_t *task);






/****************************************************************************************************************************************
                                        				GetExeTime
*****************************************************************************************************************************************
DESCRIPTION: return when the action starts to run.
	
ARGUMENTS:

task - the task that we want to get the time from.
	
RETURN VALUE: return when the action starts to run.
	
complexity: O(1).
****************************************************************************************************************************************/
time_t TaskGetExeTime(const task_t *task);






/****************************************************************************************************************************************
                                        				UpdateTimeToRun
*****************************************************************************************************************************************
DESCRIPTION: update the time that the action will happen again.
	
ARGUMENTS:

task - the task that the time will be updated.
	
RETURN VALUE: non 
	
complexity: O(1).
****************************************************************************************************************************************/
void TaskUpdateTimeToRun(task_t *task);





/****************************************************************************************************************************************
                                        				GetUid
*****************************************************************************************************************************************
DESCRIPTION: return the uid of the task.
	
ARGUMENTS:

task - the task that we want its uid from.
	
RETURN VALUE: the uid of the task.
	
complexity: O(1).
****************************************************************************************************************************************/
ilrd_uid_t TaskGetUid(const task_t *task);





/****************************************************************************************************************************************
                                        				Cmp
*****************************************************************************************************************************************
DESCRIPTION: compare the priority of two tasks based on their time exe, the one who has less time to execute will be first.
	
ARGUMENTS:

task1 - the first task we wanna compare.
task2 - the first task we wanna compare.
	
RETURN VALUE: if positive, the first task is in second priority. if negative, the first task is in first priority. if equal, return 0
	
complexity:  O(1).
****************************************************************************************************************************************/
int TaskCmp(const void *task1, const void *task2);








#endif /*TASK_H*/









