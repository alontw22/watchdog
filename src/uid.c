#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>

/* Phase 2*/
#include <pthread.h>/*pthread_create()*/
#include <stdatomic.h>/*atomic_int*/


#include "uid.h"

#define TRUE 1
#define FALSE 0
static size_t general_counter = 0;

atomic_int general_counter_phase2 = 0;/*phase 2*/





const ilrd_uid_t g_BadUid = {0,0,0};

ilrd_uid_t UIDCreate()
{
	ilrd_uid_t new_uid;
	
	new_uid.counter = ++general_counter;
	new_uid.pid = getpid();
	new_uid.current_time = time(NULL);
	
	return new_uid;
}

int UIDIsSame(ilrd_uid_t uid1, ilrd_uid_t uid2)
{
	return (uid1.counter == uid2.counter) && (uid1.pid == uid2.pid) && (uid1.current_time == uid2.current_time);
}




/*
	Phase 2 - threaded safe
*/




ilrd_uid_t UIDCreatePhase2()
{
	ilrd_uid_t new_uid;
	
	new_uid.pid = getpid();

	new_uid.counter = ++general_counter_phase2;
	new_uid.current_time = time(NULL);
	
	return new_uid;
}




