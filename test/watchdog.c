#define _POSIX_C_SOURCE 200809L

/*========================================== Libraries ===========================================================*/
#include <stdio.h>/*printf()*/
#include <sys/signal.h>/*sigaction()*/
#include <stdlib.h>/*setenv()*/
#include <string.h> /*memset()*/
#include <unistd.h>/*fork() , execvp(), getppid*/
#include <pthread.h>/**/
#include <semaphore.h>/*sem_open()*/
#include <stdatomic.h>/*atomic_int()*/

#include "scheduler.h"
#include "watchdog_dynamic_library.h"
#include "utilities.h"



/*========================================== Global Varibles ===================================================*/

static atomic_int stop_flag = 0;

/*========================================== Signal Handler ====================================================*/

static void SigUser2Handler()
{
    stop_flag = TRUE;
}

/*----------------------------------------------------------------------------------------------------------------*/


int main(int argc, char *argv[])
{

    /*When running this file it will collapse immidiatly because the initialization in user did't happaned yet*/

    struct sigaction sig_user2_handler; /* Structure describing the action to be taken when a signal arrives. */
    
    parameters_t *params;

    char env_buffer[50];

    /*------------------------------Initialize signal-----------------------------*/

    memset(&sig_user2_handler, 0, sizeof(sig_user2_handler)); /*initialize sig_user2_handler to 0 */

    sig_user2_handler.sa_sigaction = SigUser2Handler; /*assigns with SIGUSR1  our handler - SigUser1Handler Function*/
    sig_user2_handler.sa_flags = SA_SIGINFO; /*assigns with SIGUSR the PID of its sender*/
    sigaction( SIGUSR2 , &sig_user2_handler, NULL); /*create the signalhandler of user process*/

    /*----------------------------------------------------------------------------*/

    UNUSED(argc);

    /* Set enviroment varible */
    setenv("WD_PID", env_buffer,1);

    params = WatchdogStart( argv );

    while( TRUE )
    {

        if( TRUE == stop_flag )
        {
            
            WatchdogStop( params );

            break;
        }
        
    }
    

    return 0;
}







