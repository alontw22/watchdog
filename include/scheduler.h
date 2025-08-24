#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stddef.h> /*size_t*/

#include "p_queue.h"
#include "task.h"



typedef struct scheduler scheduler_t;


/******************************************************************************************************************************************
                                        				create
*******************************************************************************************************************************************
DESCRIPTION: create a new scheduler and return a pointer to the new one.
	
ARGUMENTS: non.
	
RETURN VALUE:pointer to the new scheduler
	
complexity: O(1)
*****************************************************************************************************************************************/
scheduler_t *SchedulerCreate();



/*****************************************************************************************************************************************
                                        				Destroy
******************************************************************************************************************************************
DESCRIPTION: free and destroy all the elements (tasks) in the scheduler.
	
ARGUMENTS: address of the scheduler.
	
RETURN VALUE: non.
	
complexity: O(n)
****************************************************************************************************************************************/
void SchedulerDestroy(scheduler_t *scheduler);






/*****************************************************************************************************************************************
                                        				AddTask
******************************************************************************************************************************************
DESCRIPTION: add new task to the scheduler, it will be loacted by the priority of execution time (the smaller is first).
	
ARGUMENTS:

scheduler - added to this scheduler.
time interval - when the task function will happan every time.
task_func - pointer to function that do somthing with the task.
param - the paramater of the task.
	
RETURN VALUE: return the uid of the new_task.
	
complexity : best case: O(1), worst case: O(n)
****************************************************************************************************************************************/
ilrd_uid_t SchedulerAddTask(scheduler_t *scheduler, size_t time_interval, int(*task_func)(void *param), void *param);





/*****************************************************************************************************************************************
                                        				RemoveTask
******************************************************************************************************************************************
DESCRIPTION: remove the task from the scheduler.
	
ARGUMENTS: 

scheduler - the scheduler that the task will be removed from.
uid - the uid of the task that will be removed.
	
RETURN VALUE: 0 if success, 1 if fail.
	
complexity: best case: O(1), worst case: O(n)
****************************************************************************************************************************************/
int SchedulerRemoveTask(scheduler_t *scheduler, ilrd_uid_t uid);





/****************************************************************************************************************************************
                                        				Run
*****************************************************************************************************************************************
DESCRIPTION: run on all tasks and execute each task func. stops if the  scheduler is empty/ euqueue is faild / flag is changed to 1(0 by default).
	
ARGUMENTS:

scheduler - the scheduler all the description above will happan.

	
RETURN VALUE
	1 is empty scheduler queue
	2 is euqueue is faild
	3 is for flag is changed
	
complexity: depends on the user decision, can be anything*/

/****************************************************************************************************************************************/
int SchedulerRun(scheduler_t *scheduler);




/****************************************************************************************************************************************
                                        				Stop
*****************************************************************************************************************************************
DESCRIPTION: turn on the flag of the scheduler (turn it to 1)
	
ARGUMENTS:

scheduler - the scheduler that his flag turn on.
	
RETURN VALUE: non.
	
complexity: O(1)
****************************************************************************************************************************************/
void SchedulerStop(scheduler_t *scheduler);




/****************************************************************************************************************************************
                                        				Size
*****************************************************************************************************************************************
DESCRIPTION: return the size of the scheduler.
	
ARGUMENTS: the scheduler that his size his checked
	
RETURN VALUE: size of the scheduler.
	
complexity: O(n)
****************************************************************************************************************************************/
size_t SchedulerSize(scheduler_t *scheduler);






/****************************************************************************************************************************************
                                        				IsEmpty
*****************************************************************************************************************************************
DESCRIPTION: checks if the scheduler is empty.
	
ARGUMENTS: the scheduler.
	
RETURN VALUE: 1 if empty, 0 for false.
	
complexity: O(n)
****************************************************************************************************************************************/
int SchedulerIsEmpty(scheduler_t *scheduler);






/****************************************************************************************************************************************
                                        				Clear
*****************************************************************************************************************************************
DESCRIPTION: destroy and frees all the tasks in schedular.
	
ARGUMENTS: the schedular.
	
RETURN VALUE: non.
	
complexity: O(n)
****************************************************************************************************************************************/
void SchedulerClear(scheduler_t *scheduler);



#endif /*SCHEDULER_H*/


