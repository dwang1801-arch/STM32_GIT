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
#include "stdio.h"
#include "usart.h"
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

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for LED_Task */
osThreadId_t LED_TaskHandle;
const osThreadAttr_t LED_Task_attributes = {
  .name = "LED_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for KEY_Task */
osThreadId_t KEY_TaskHandle;
const osThreadAttr_t KEY_Task_attributes = {
  .name = "KEY_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for LOG_Task */
osThreadId_t LOG_TaskHandle;
const osThreadAttr_t LOG_Task_attributes = {
  .name = "LOG_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for H_Task */
osThreadId_t H_TaskHandle;
const osThreadAttr_t H_Task_attributes = {
  .name = "H_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for M_Task */
osThreadId_t M_TaskHandle;
const osThreadAttr_t M_Task_attributes = {
  .name = "M_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for L_Task */
osThreadId_t L_TaskHandle;
const osThreadAttr_t L_Task_attributes = {
  .name = "L_Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for Mutex01 */
osMutexId_t Mutex01Handle;
const osMutexAttr_t Mutex01_attributes = {
  .name = "Mutex01"
};
/* Definitions for BinarySem01 */
osSemaphoreId_t BinarySem01Handle;
const osSemaphoreAttr_t BinarySem01_attributes = {
  .name = "BinarySem01"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xffff);
    return ch;
}
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void LED_Task_Func(void *argument);
void KEY_Task_Func(void *argument);
void LOG_Task_Func(void *argument);
void H_Task_Func(void *argument);
void M_Task_Func(void *argument);
void L_Task_Func(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of Mutex01 */
  Mutex01Handle = osMutexNew(&Mutex01_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of BinarySem01 */
  BinarySem01Handle = osSemaphoreNew(1, 1, &BinarySem01_attributes);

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

  /* creation of LED_Task */
  LED_TaskHandle = osThreadNew(LED_Task_Func, NULL, &LED_Task_attributes);

  /* creation of KEY_Task */
  KEY_TaskHandle = osThreadNew(KEY_Task_Func, NULL, &KEY_Task_attributes);

  /* creation of LOG_Task */
  LOG_TaskHandle = osThreadNew(LOG_Task_Func, NULL, &LOG_Task_attributes);

  /* creation of H_Task */
  H_TaskHandle = osThreadNew(H_Task_Func, NULL, &H_Task_attributes);

  /* creation of M_Task */
  M_TaskHandle = osThreadNew(M_Task_Func, NULL, &M_Task_attributes);

  /* creation of L_Task */
  L_TaskHandle = osThreadNew(L_Task_Func, NULL, &L_Task_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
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

/* USER CODE BEGIN Header_LED_Task_Func */
/**
* @brief Function implementing the LED_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LED_Task_Func */
void LED_Task_Func(void *argument)
{
  /* USER CODE BEGIN LED_Task_Func */
  /* Infinite loop */
  for(;;)
  {

  }
  /* USER CODE END LED_Task_Func */
}

/* USER CODE BEGIN Header_KEY_Task_Func */
/**
* @brief Function implementing the KEY_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_KEY_Task_Func */
void KEY_Task_Func(void *argument)
{
  /* USER CODE BEGIN KEY_Task_Func */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END KEY_Task_Func */
}

/* USER CODE BEGIN Header_LOG_Task_Func */
/**
* @brief Function implementing the LOG_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LOG_Task_Func */
void LOG_Task_Func(void *argument)
{
  /* USER CODE BEGIN LOG_Task_Func */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END LOG_Task_Func */
}

/* USER CODE BEGIN Header_H_Task_Func */
/**
* @brief Function implementing the H_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_H_Task_Func */
void H_Task_Func(void *argument)
{
  /* USER CODE BEGIN H_Task_Func */
  /* Infinite loop */
  for(;;)
  {
    osMutexAcquire(Mutex01Handle, osWaitForever);  /* 互斥锁*/
    /* osSemaphoreAcquire(BinarySem01Handle, osWaitForever); 信号量*/
    printf("H_Task get mutex, start\r\n");
    osDelay(1000);
    printf("H_Task give mutex, end\r\n");
    osMutexRelease(Mutex01Handle);  /* 互斥锁*/
    /* osSemaphoreRelease(BinarySem01Handle); 信号量*/
    osDelay(50);
  }
  /* USER CODE END H_Task_Func */
}

/* USER CODE BEGIN Header_M_Task_Func */
/**
* @brief Function implementing the M_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_M_Task_Func */
void M_Task_Func(void *argument)
{
  /* USER CODE BEGIN M_Task_Func */
  /* Infinite loop */
  for(;;)
  {
    printf("M_Task use cpu, but do nothing\r\n");
    osDelay(1000);
  }
  /* USER CODE END M_Task_Func */
}

/* USER CODE BEGIN Header_L_Task_Func */
/**
* @brief Function implementing the L_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_L_Task_Func */
void L_Task_Func(void *argument)
{
  /* USER CODE BEGIN L_Task_Func */
  /* Infinite loop */
  for(;;)
  {
    osMutexAcquire(Mutex01Handle, osWaitForever);  /* 互斥锁*/
    /* osSemaphoreAcquire(BinarySem01Handle, osWaitForever); 信号量*/
    printf("L_Task get mutex, start\r\n");
    HAL_Delay(3000);
    printf("L_Task give mutex, end\r\n");
    osMutexRelease(Mutex01Handle);  /* 互斥锁*/
    /* osSemaphoreRelease(BinarySem01Handle); 信号量*/
    osDelay(1000);
  }
  /* USER CODE END L_Task_Func */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

