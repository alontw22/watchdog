


/*========================================== Libraries ===========================================================*/

/* allows you to use functions that are not part of the standard C library but are part of the POSIX.1 standard*/
#define _POSIX_C_SOURCE 200809L /* sa_sigaction*/

#include <stdio.h>/*printf()*/
#include <pthread.h>/*pthread_create()*/
#include <stdlib.h>/*malloc(), free(), exit()*/
#include <unistd.h>/*fork() , execvp(), getppid*/
#include <sys/wait.h>/*wait()*/
#include <semaphore.h>/*sem_open()*/
#include <fcntl.h>/*O_CREAT, S_IWUSR*/
#include <sys/signal.h>/*sigaction()*/
#include <stdatomic.h>/*atomic_int()*/
#include <signal.h> /*kill*/
#include <string.h>/*strlen()*/
#include <assert.h>/*assert()*/
#include <sys/stat.h>

#include "scheduler.h" /*my scheduler*/
#include "utilities.h"/*my utilities*/
#include "watchdog_dynamic_library.h"

/*========================================== Defines ===========================================================*/

#define USER 0
#define WD 1

#define TIME_INTERVAL 10
#define VALID_RESULT 3

#define START 0
#define STOP 1

#define CHECK_INTERVAL 4
#define SEND_INTERVAL 2

#define COUNTER_LIMIT 5

/*========================================== Global Varibles ===================================================*/

static atomic_int counter = 0;
int is_fail = FALSE;

/*============================================== Struct Parameters ==============================================*/

struct parameters
{
    scheduler_t *scheduler;
    sem_t *semaphore;
    char *program_path; /* each process stores the program path of the other - for revive*/
    char **argv;
    int user_or_wd;
    pid_t pid; /* each process stores the pid of the other*/
};


/*============================================== Signals Handlers =================================================*/

static void SigUser1Handler()
{
    counter = 0;
}

/*============================================== Destroy Functions =================================================*/


static void *CloseSemaphore( void *params )
{

    parameters_t *p_params = NULL;

    assert( NULL != params );

    p_params = ( parameters_t* )params;

    sem_close( p_params->semaphore );

    return NULL;
}


/*-----------------Destroy All Params------------*/

static void DestroyParams(parameters_t *params)
{

    pthread_t semaphore_close;

    assert( NULL != params );

    /*Have finish closing the semaphore before destroy the params */
    while( 0 != pthread_create( &semaphore_close, NULL, CloseSemaphore, params ) );
    pthread_join( semaphore_close, NULL );

    SchedulerStop(params->scheduler);
    SchedulerDestroy(params->scheduler);
    
    free(params->program_path);
    free(params);

    params = NULL;

}

/*----------------Free Parmas And Close Semaphore-------------*/

static void FreeParmasAndCloseSem( parameters_t *params )
{

    assert( NULL != params );

    if( SUCCESS != sem_close( params->semaphore ) )
    {
        #ifndef NDEBUG
        perror("Error in sem_close \n");
        #endif
    }

    free( params );
}

/*====================================================== Revive =========================================================*/


static void *Revive( parameters_t *params )
{

    pid_t pid;

    assert( NULL != params );
    
    /* create a child process */
    pid = fork();

    /*
    now now 2 processes are running,
    we need to check if the pid = 0 so this is the child
    */

    if ( -1 == pid )
    {
        #ifndef NDEBUG
        perror("\nFailed forking child\n\n");
        #endif
        
        is_fail = TRUE;

    }
    else if ( 0 == pid )
    {

        /*This is the execuation the exec file( .out)*/

        unsetenv("WD_PID"); /* delete the env varible so when it calls the start function it will get in the user section*/

        if (execvp(params->program_path, params->argv) < 0)
        {
            printf("\nCouldn't execute exec file.");
            return NULL;
        }

        exit(SUCCESS);

    }
    /* if the father process is runnning( user running )*/
    else
    {
        if( USER == params->user_or_wd )
        {

            params->pid = pid; /* set the pid son of the user to: son process (watchdog, from fork)*/
            /* counter = 0, because it can does couple time fork */
            counter = 0;
        }
        /*if WD*/
        else
        {
            /* stop the wd process and do restart to user process */
            WatchdogStop( params );
        }
    }

    return NULL;

}



/*======================================== Scheduler's Tasks functions ==============================================*/

/*..............................Task 1 of the scheduler...................................*/

static int CheakCounter(void *params)
{

    parameters_t *p_params = NULL;
    
    assert( NULL != params );

    p_params = (parameters_t*)params;

    #ifndef NDEBUG

    if (0 == p_params->user_or_wd)/*user process - revive watchdog*/
    {
        printf("\n--------------------------User Process-------------------------------\n");
        printf("the user process pid is: %d\n ",getpid()) ;    
        printf("counter = %d\n", counter);
        printf("\n----------------------------------------------------------------------\n");
    }

    else/*watchdog process - revive user*/
    {
        printf("\n------------------------Watchdog Process------------------------------\n");
        printf("the watchdog process pid is: %d\n ",getpid()) ;    
        printf("counter = %d\n", counter);
        printf("\n----------------------------------------------------------------------\n");
    }

    #endif

    if( counter > COUNTER_LIMIT )
    {
        Revive(p_params);
    }

    return SUCCESS;

}

/*..............................Task 2 of the scheduler...................................*/

/* Task 2 of scheduler */
static int SendSignal(void *params)
{

    parameters_t *p_params = NULL;
    
    assert( NULL != params );

    p_params = (parameters_t*)params;

    kill( p_params->pid, SIGUSR1 );

    ++counter;

    return SUCCESS;
}



/*========================================================================================================*/

/*======================================== Thread Functions ==============================================*/


/*------------------- Initialize Schedluer ----------------*/

static void *InitScheduler(void *params)
{
    
    parameters_t *p_params = NULL;
    
    assert( NULL != params );

    p_params = (parameters_t*)params;
    p_params->scheduler = SchedulerCreate();

    if( NULL == p_params->scheduler )
    {
        is_fail = TRUE;
        return NULL;
    }

    if( TRUE == UIDIsSame(g_BadUid, SchedulerAddTask(p_params->scheduler, CHECK_INTERVAL, CheakCounter, p_params )) )
    {
        is_fail = TRUE;
        return NULL;
    }

    if( TRUE == UIDIsSame(g_BadUid, SchedulerAddTask(p_params->scheduler, SEND_INTERVAL, SendSignal, p_params ) ) )
    {
        is_fail = TRUE;
        return NULL;
    }


    return NULL;

}


/*------------------- Runner of Schedluer ----------------*/


static void *RunnerSchedluer(void *params)
{

    parameters_t *p_params = NULL;
    
    assert( NULL != params );

    p_params = (parameters_t*)params;

    if( VALID_RESULT != SchedulerRun( p_params->scheduler ) )
    {
        is_fail = TRUE;
    }

    return NULL;
}




/*======================================= Init And Run Scheduler =============================================*/




static int InitAndRunScheduler( parameters_t *params, char *program_path )
{

    pthread_t init_thread;
    pthread_t running_thread;

    assert( NULL != params );
    assert( NULL != program_path );

    params->program_path = (char*)malloc( sizeof(char) * strlen(program_path) + 1 );
    
    if( NULL == params->program_path )
    {
        #ifndef NDEBUG
        perror("Error in malloc program_path \n");
        #endif

        FreeParmasAndCloseSem(params);
        
        return FAIL;
    }

    strcpy(params->program_path, program_path);
    
    
    while( SUCCESS != pthread_create( &init_thread, NULL, InitScheduler, params ) );

    /*must wait for complete the initialization before continue*/
    if( SUCCESS != pthread_join(init_thread, NULL))
    {
        #ifndef NDEBUG
        perror("Error in pthread_join \n");
        #endif

        FreeParmasAndCloseSem( params );
        SchedulerDestroy( params->scheduler );

        return FAIL;
    }
    

    /* The varible is_fail can be changed from InitScheduler function */
    
    if( TRUE == is_fail )
    {
        #ifndef NDEBUG
        perror("Error in initialization of scheduler \n");
        #endif

        if( SUCCESS != sem_close( params->semaphore ) )
        {
            #ifndef NDEBUG
            perror("Error in sem_close \n");
            #endif
        }

        free( params->program_path );
        free( params );

        return FAIL;
    }

    if( USER == params->user_or_wd )
    {
        /*wating for the child process(the watchdog process) to be created and inside it-
         initialize signal handler before the user process send to him signal*/
        
        sem_wait(params->semaphore);
        
    }
    else
    {
        /*after initialize the watchdog process, can run the user's scheduler( in user process )*/
        sem_post(params->semaphore);
    }

    while( 0 != pthread_create( &running_thread, NULL, RunnerSchedluer, params ) );


    return SUCCESS;

}


/*========================================================= Watchdog Start =======================================================*/



parameters_t *WatchdogStart(char *argv[])
{

    parameters_t *params = NULL;
    pid_t pid;

    char *watchdog_exe_path = "./watchdog.out";

    struct sigaction sig_user1_handler; /* Structure describing the action to be taken when a signal arrives. */

    params = (parameters_t*)malloc( sizeof(parameters_t) );

    if( NULL == params )
    {
        #ifndef NDEBUG
        perror("Error in malloc\n");
        #endif

        return NULL;
    }

    sem_unlink("project");
    params->semaphore = sem_open("project", O_CREAT, S_IWUSR, 0); /* S_IWUSR - open with premission of writing*/

    if( SEM_FAILED == params->semaphore )
    {
        free( params );
        return NULL;
    }


    /*------------------------------Initialize signal-----------------------------*/
    
    memset(&sig_user1_handler, 0, sizeof(sig_user1_handler)); /* initialize sig_user1_handler to 0 */

    sig_user1_handler.sa_sigaction = SigUser1Handler; /* assigns with SIGUSR1  the handler - SigUser1Handler Function */
    sig_user1_handler.sa_flags = SA_SIGINFO; /* assigns with SIGUSR the PID of its sender */

    sigaction( SIGUSR1, &sig_user1_handler, NULL); /* create the signalhandler of user process */


    /*----------------------------------------------------------------------------*/

    params->argv = argv;

    

    /*If user process*/
    if( NULL == getenv("WD_PID") )
    {

        params->user_or_wd = USER;

        /* create a child process */
        pid = fork();
    
        /*
        now 2 processes are running,
        we need to check if the pid = 0 so this is the child
        */

        if ( -1 == pid )
        {

            #ifndef NDEBUG
            perror("\nFailed forking child\n\n");
            #endif

            FreeParmasAndCloseSem(params);

            return NULL;
        }
        else if ( 0 == pid )
        {
            /* This is the execuation wd.out */
            /*argv - the varible that we take to the image of the exectuation of args[0],
            in this case it's the path of the user_process */
            if(execvp(watchdog_exe_path, argv) < 0)
            {
                #ifndef NDEBUG
                printf("\nCouldn't execute exec file.\n");
                #endif

                FreeParmasAndCloseSem(params);
            }

            /* turn to fail*/
            exit(SUCCESS);

        }
        /* if the father process is runnning*/
        else
        {   
            params->pid = pid; /* son process (watchdog) */
            if( FAIL == InitAndRunScheduler( params, watchdog_exe_path ) )
            {
                return NULL;
            }
        }
    }
    /*if watchdog*/
    else
    {
        params->user_or_wd = WD;

        pid = getppid(); /*get the pid of parent process(the user process)*/
        params->pid = pid;

        /*argv[0] - user process path to user.out*/
        if( FAIL == InitAndRunScheduler( params, argv[0] ) )
        {
            return NULL;
        }

    }

    return params;

}


/*========================================================= Watchdog Stop =======================================================*/


int WatchdogStop(parameters_t *params)
{

    assert( NULL != params );

    if (USER == params->user_or_wd)
    {
        kill(params->pid, SIGUSR2);
    }
    
    DestroyParams(params);

    return SUCCESS;
    
}



