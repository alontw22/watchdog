
#ifndef UID_H
#define UID_H

#include <time.h>
#include <sys/types.h>



typedef struct uid ilrd_uid_t;
struct uid  					/*  in header file */
{
	size_t counter; 
	pid_t pid;	 				/*getpid (void) */
	time_t current_time; 		/*use ctime func */
};

ilrd_uid_t UIDCreate();

int UIDIsSame(ilrd_uid_t uid1, ilrd_uid_t uid2);

extern const ilrd_uid_t g_BadUid;


/*=======Phase 2=======*/

ilrd_uid_t UIDCreatePhase2();


#endif /*UID_H*/

