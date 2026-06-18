/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usart.h"  /* for HAL_UART_Transmit() and the huart2 handle */
#include <stdio.h>  /* for snprintf() */
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/**
 * @brief Handle for the periodic sensor-sampling task (placeholder for the BME280 driver).
 */
static TaskHandle_t xSensorSampleTaskHandle = NULL;

/**
 * @brief Handle for the periodic status-report task.
 */
static TaskHandle_t xStatusReportTaskHandle = NULL;

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
static void vTaskSensorSample(void *argument);
static void vTaskStatusReport(void *argument);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  xTaskCreate(vTaskSensorSample,        /* task function to run                       */
              "SensorSample",           /* name, debug purposes only                  */
              256,                      /* stack depth in WORDS -> 256*4 = 1024 bytes */
              NULL,                     /* no parameter passed                        */
              2,                        /* priority                                    */
              &xSensorSampleTaskHandle);

  xTaskCreate(vTaskStatusReport,
              "StatusReport",
              256,
              NULL,
              1,                        /* priority: deliberately lower than SensorSample */
              &xStatusReportTaskHandle);
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/**
 * @brief  Periodic placeholder for BME280 sampling.
 *
 * Stage 1's goal is task management, not the sensor driver, so this task
 * does not touch I2C1 yet — it only proves out the periodic-task pattern
 * the real BME280 driver will plug into later. It toggles LD4 (green) once
 * per cycle so the 1 s period is directly observable on the board.
 *
 * @param  argument Unused (required by the FreeRTOS task function signature).
 * @retval None (FreeRTOS task functions never return; the for(;;) loop is permanent).
 */
static void vTaskSensorSample(void *argument)
{
  (void)argument;  /* parameter unused; explicit cast silences -Wunused-parameter */

  for (;;)
  {
    HAL_GPIO_TogglePin(LD4_GPIO_Port, LD4_Pin);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

/**
 * @brief  Periodic placeholder for status reporting over USART2.
 *
 * Runs at a lower priority than vTaskSensorSample(): if both tasks are
 * ready at the same tick, the scheduler always picks SensorSample first.
 * Deliberately independent of vTaskSensorSample() (no shared data) so that
 * Stage 1 stays scoped to task/priority/scheduling concepts — inter-task
 * data sharing is introduced later, once queues are covered.
 *
 * @param  argument Unused (required by the FreeRTOS task function signature).
 * @retval None
 */
static void vTaskStatusReport(void *argument)
{
  (void)argument;
  char message[64];
  int length;

  for (;;)
  {
    length = snprintf(message, sizeof(message), "[STATUS] uptime=%lu ms\r\n",
                       (unsigned long)(xTaskGetTickCount() * portTICK_PERIOD_MS));

    if (length > 0)
    {
      HAL_UART_Transmit(&huart2, (uint8_t *)message, (uint16_t)length, HAL_MAX_DELAY);
    }

    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

/* USER CODE END Application */

