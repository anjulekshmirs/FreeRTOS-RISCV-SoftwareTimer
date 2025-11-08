#include <stdio.h>
#include <stdlib.h>     // for rand()
#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"
/*------------------------------------------------------------------------------------------
 * Macro definitions
 Define the event bits for sensor
 -------------------------------------------------------------------------------------------*/
#define SENSOR1_BIT      (1<<0)
#define SENSOR2_BIT      (1<<1)
#define SENSOR4_BIT      (1<<2)

/*------------------------------------------------------------------------------------------
 * Global definitions
 Event group handle
 -------------------------------------------------------------------------------------------*/
static EventGroupHandle_t xSensorEventGroup;

/*------------------------------------------------------------------------------------------
 * Function Prototypes
 -------------------------------------------------------------------------------------------*/
static void vSensorTask(void *pvParameters);
static void vControllerTask(void *pvParameters);

/*------------------------------------------------------------------------------------------
 * Main Application Function
 -------------------------------------------------------------------------------------------*/
void main_blinky(void)
{
    /*create an event group*/
    xSensorEventGroup=xEventGroupCreate();
    if (xSensorEventGroup == NULL)
    {
        printf("SensorEventGroup create failed\r\n");
        for (;;);
    }


    /* Create Sensor Task */
    xTaskCreate(vSensorTask, "Sensor1", configMINIMAL_STACK_SIZE, (void*)SENSOR1_BIT, 1, NULL);
    xTaskCreate(vSensorTask, "Sensor2", configMINIMAL_STACK_SIZE, (void*)SENSOR2_BIT, 1, NULL);
    xTaskCreate(vSensorTask, "Sensor4", configMINIMAL_STACK_SIZE, (void*)SENSOR4_BIT, 1, NULL);
 
    /* Create Controller Task */
    xTaskCreate(vControllerTask, "Controller", configMINIMAL_STACK_SIZE * 2, NULL, 2, NULL);

    /* Start scheduler */
    vTaskStartScheduler();

    for (;;);
}


/*------------------------------------------------------------------------------------------
 * Sensor Task
 -------------------------------------------------------------------------------------------*/
static void vSensorTask(void *pvParameters)
{
    EventBits_t sensor_bits=(EventBits_t)pvParameters;
    const TickType_t xDelay=pdMS_TO_TICKS(1000+(rand()%1000));

    while (1)
    {
        vTaskDelay(xDelay); // delay
        printf("Sensor %u: Data ready\n",sensor_bits);
        xEventGroupSetBits(xSensorEventGroup,sensor_bits);
    }
}

/*------------------------------------------------------------------------------------------
 * Controller Task
 -------------------------------------------------------------------------------------------*/
static void vControllerTask(void *pvParameters)
{
    const EventBits_t xAllSensors = SENSOR1_BIT | SENSOR2_BIT | SENSOR4_BIT;


    while (1)
    {
        printf("\nController waiting for all sensors...\n");
        xEventGroupWaitBits(
            xSensorEventGroup,
            xAllSensors,
            pdTRUE,// clear on exit
            pdTRUE,// wait for all bits
            portMAX_DELAY);
        printf("All Sensors are ready. Processing data ....\n");
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}
