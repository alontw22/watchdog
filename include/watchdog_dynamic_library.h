#ifndef WATCHDOG_H
#define WATCHDOG_H


typedef struct parameters parameters_t;

/******************************************************************************************************************************************
                                        				WatchdogStart
*******************************************************************************************************************************************
* DESCRIPTION:
 *    Starts the watchdog protection mechanism. Once enabled, if the user program crashes or becomes unresponsive, 
 *    the watchdog will automatically restart it. Protection remains active until explicitly stopped with WatchdogStop().
 
 * ARGUMENTS:
 *    argv - Command-line arguments array (must include the full path to `watchdog.out` as argv[1]).
 
 * RETURN VALUE:
 *    Returns a pointer to a parameters_t structure, which holds the watchdog context. 
 *    This pointer must be saved by the user and later passed to WatchdogStop() to properly stop the watchdog.
 *
	
*****************************************************************************************************************************************/
parameters_t *WatchdogStart(char *argv[]);

/* Warning! The file `watchdog.out` must exist in the same directory as the user program executable. */


/******************************************************************************************************************************************
                                        				WatchdogStop
*******************************************************************************************************************************************
* DESCRIPTION:
    Stops the watchdog protection. After this call, the program will no longer be automatically restarted 
    in case of a crash.
 
 * ARGUMENTS:
     params - Pointer to the parameters_t structure originally returned by WatchdogStart().
 
 * RETURN VALUE:
     Returns 0 on success, or a non-zero value on failure.
	
*****************************************************************************************************************************************/
int WatchdogStop(parameters_t *params);


#endif /*WATCHDOG_H*/
