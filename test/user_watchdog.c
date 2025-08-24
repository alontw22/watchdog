#define _POSIX_C_SOURCE 200809L

#include <stdio.h>/*printf()*/
#include <stdlib.h>

#include "scheduler.h"
#include "watchdog_dynamic_library.h"
#include "utilities.h"


int main(int argc, char *argv[])
{

    parameters_t *params = NULL;

    UNUSED(argc);

    params = WatchdogStart(argv);

    
    while( TRUE )
    {
        
    }


    if( NULL == params )
    {
        #ifndef NDEBUG
        printf("There is an error in the dynamic library!\n");
        #endif

        return FAIL;
    }
    
    WatchdogStop(params);

    printf("Print after stop\n");


    return 0;
}

