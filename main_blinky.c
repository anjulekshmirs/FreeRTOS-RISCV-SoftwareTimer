#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
/*------------------------------------------------------------------------------------------
 * Macro definitions
 -------------------------------------------------------------------------------------------*/
#define HEARTBEAT_PERIOD_MS     1000

/*------------------------------------------------------------------------------------------
 * Global definitions
 
 -------------------------------------------------------------------------------------------*/
static TimerHandle_t xHeartBeatTimer=NULL;

static volatile uint32_t ulIdleCycleCount=0;

/*------------------------------------------------------------------------------------------
 * Function Prototypes
 -------------------------------------------------------------------------------------------*/
static void vHeartbeatCallback(TimerHandle_t xTimer);
void vApplicationIdleHook(void);

/*------------------------------------------------------------------------------------------
 * Main Application Function
 -------------------------------------------------------------------------------------------*/
void main_blinky(void)
{
    printf("FreeRTOS Software Timer + Idle Hook Demo Started\n");

    /*create a software timer*/
    xHeartBeatTimer=xTimerCreate(
        "HeartBeatTimer",
        pdMS_TO_TICKS(HEARTBEAT_PERIOD_MS),
        pdTRUE,
        (void*)0,
        vHeartbeatCallback);
    if (xHeartBeatTimer == NULL)
    {
        printf("Software Timer create failed\r\n");
        for (;;);
    }
    /*Start the timer*/
    if(xTimerStart(xHeartBeatTimer,0)!=pdPASS)
    {
        printf("Failed to start heartbeat timer\n");
        for (;;);
    }

    /* Start scheduler */
    vTaskStartScheduler();

    for (;;);
}


/*------------------------------------------------------------------------------------------
 * Timer Callback Function
 -------------------------------------------------------------------------------------------*/
static void vHeartbeatCallback(TimerHandle_t xTimer)
{
    static int toggle=0;
    toggle=!toggle;
    printf("HeartBeat: %s \n",toggle?"ON":"OFF");
}

/*------------------------------------------------------------------------------------------
 * Idle Hook Function
 -------------------------------------------------------------------------------------------*/
void vApplicationIdleHook(void)
{
    /* Called every time the scheduler has no ready tasks */
    ulIdleCycleCount++;
    if ((ulIdleCycleCount % 1000000UL) == 0)
    {
        printf("CPU Idle cycles: %u\n", (unsigned int)ulIdleCycleCount);
    }    
}
