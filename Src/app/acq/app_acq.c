/*
 * KumulusOne project V1.0.0
 * Copyright (C) 2023 Sofiatech Tunisia. All Rights Reserved.
 *
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

/**
 * @file app_acq.c
 * @brief Acquisition application.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "app.h"
#include "bsp_uart.h"
#include "bsp_aks.h"
#include "bsp_eth.h"
#include "bsp_dht.h"
#include "bsp_ls1.h"
#include "bsp_pt1.h"
#include "tbx_avg.h"

/* Private defines ------------------------------------------------------------------------------*/
#define APP_ACQ_READ_DATA_EVENT                  0xDEADBEEF
#define APP_ACQ_PUSH_DATA_EVENT                  0xBABEFACE
#define APP_ACQ_SENSING_TIMER_PERIOD_MS          100
#define APP_ACQ_PUSHING_TIMER_PERIOD_MS          2000
#define APP_ACQ_MAX_DATA_BUFFER_LENGTH           128
#define APP_ACQ_MAX_ADC_SAMPLES_COUNT            8

#define APP_ACQ_CONVERT_PRESSURE_TO_VOLUME(pressure)  (4.3513245475 * log((pressure)/100) + 3.7106218629)

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  _U16 tu16Values[APP_ACQ_MAX_ADC_SAMPLES_COUNT];
  _U32 u32Sum;
  _U16 u16Value;
}app_acq_avg_t;

typedef struct
{
  osThreadId stThread;
  osMessageQId stQueue;
  osTimerId stSensingTimer;
  osTimerId stPushingTimer;
  _CHAR tcDataBuffer[APP_ACQ_MAX_DATA_BUFFER_LENGTH];
  app_acq_avg_t stAksAverage;
  app_acq_avg_t stPT1Average;
  _U08 u08Position;
}app_acq_main_t;

/* Private function prototypes ------------------------------------------------------------------*/
static void _app_acq_thread_handler(void const * argument);
static void _app_acq_sensing_timer_handler(void const *argv);
static void _app_acq_pushing_timer_handler(void const *argv);
static void _app_cmd_process_read_data_event(void);
static void _app_cmd_process_push_data_event(void);

/* Private variables ----------------------------------------------------------------------------*/
static app_acq_main_t ACQi_stMain;

/* Private functions ----------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Sensing timer handler callback
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_acq_sensing_timer_handler(void const *argv)
{
  (void) argv;
  osMessagePut(ACQi_stMain.stQueue, APP_ACQ_READ_DATA_EVENT, osNoWait);
}

/** ***********************************************************************************************
 * @brief      Pushing timer handler callback
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_acq_pushing_timer_handler(void const *argv)
{
  (void) argv;
  osMessagePut(ACQi_stMain.stQueue, APP_ACQ_PUSH_DATA_EVENT, osNoWait);
}

/** ***********************************************************************************************
 * @brief      Process event APP_ACQ_READ_DATA_EVENT
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_process_read_data_event(void)
{
  _U16 u16AksSample;
  _U16 u16PT1Sample;

  u16AksSample =  bsp_aks_read_raw_sample();
  ACQi_stMain.stAksAverage.u16Value = tbx_avg_calculate_moving_average(ACQi_stMain.stAksAverage.tu16Values,
                                                                       &ACQi_stMain.stAksAverage.u32Sum,
                                                                       ACQi_stMain.u08Position,
                                                                       APP_ACQ_MAX_ADC_SAMPLES_COUNT,
                                                                       u16AksSample);

  u16PT1Sample = bsp_pt1_read_raw_sample();
  ACQi_stMain.stPT1Average.u16Value = tbx_avg_calculate_moving_average(ACQi_stMain.stPT1Average.tu16Values,
                                                                       &ACQi_stMain.stPT1Average.u32Sum,
                                                                       ACQi_stMain.u08Position,
                                                                       APP_ACQ_MAX_ADC_SAMPLES_COUNT,
                                                                       u16PT1Sample);

  ACQi_stMain.u08Position = (ACQi_stMain.u08Position + 1) % APP_ACQ_MAX_ADC_SAMPLES_COUNT;
}

/** ***********************************************************************************************
 * @brief      Process event APP_ACQ_PUSH_DATA_EVENT
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_process_push_data_event(void)
{
  bsp_dht_data_t stDhtData = {0};
  _BOOL bLS1Value;
  _BOOL bOTH1Value;
  _BOOL bOTH2Value;
  _FLOAT fAksTemperature;
  _FLOAT fPT1Pressure;
  _S32 iRetVal;

  memset(ACQi_stMain.tcDataBuffer, 0x00, sizeof(ACQi_stMain.tcDataBuffer));
  bLS1Value = bsp_ls1_read_water_level();
  bOTH1Value = bsp_eth_read_temperature(BSP_ETH_OTH1);
  bOTH2Value = bsp_eth_read_temperature(BSP_ETH_OTH2);
  fAksTemperature = bsp_aks_compute_temperature(ACQi_stMain.stAksAverage.u16Value);
  fPT1Pressure = bsp_pt1_compute_pressure(ACQi_stMain.stPT1Average.u16Value);
  bsp_dht_read_data(&stDhtData);
#ifdef KUMULUS_ONE_BACKEND_V2
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                     sizeof(ACQi_stMain.tcDataBuffer),
                     "{\"TT1\":%.2f, \"TT2\":%.2f, \"WL\":%.2f, \"HT1\":%.2f, \"WATER\":%d, \"OTH1\":%d, \"OTH2\":%d}\r\n",
                     stDhtData.fTemperature,
                     fAksTemperature,
                     APP_ACQ_CONVERT_PRESSURE_TO_VOLUME(fPT1Pressure),
                     stDhtData.fHumidity,
                     bLS1Value,
                     bOTH1Value,
                     bOTH2Value);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
#else
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "TT1:%.2f\r\n",
                    stDhtData.fTemperature);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "TT2:%.2f\r\n",
                    fAksTemperature);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "WL:%.2f\r\n",
                    APP_ACQ_CONVERT_PRESSURE_TO_VOLUME(fPT1Pressure));
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "HT1:%.2f\r\n",
                    stDhtData.fHumidity);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "WATER:%d\r\n",
                    bLS1Value);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "OTH1:%d\r\n",
                    bOTH1Value);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
  iRetVal = snprintf(ACQi_stMain.tcDataBuffer,
                    sizeof(ACQi_stMain.tcDataBuffer),
                    "OTH2:%d\r\n",
                    bOTH2Value);
  if(iRetVal)
  {
    bsp_uart_write(ACQi_stMain.tcDataBuffer, (_U32) iRetVal);
  }
#endif /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      ACQ thread handler
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_acq_thread_handler(void const * argument)
{
  osEvent stEvent;

  /* Infinite loop */
  while(1)
  {
    stEvent = osMessageGet(ACQi_stMain.stQueue, osWaitForever);
    if(osEventMessage == stEvent.status)
    {
      switch(stEvent.value.v)
      {
      case APP_ACQ_READ_DATA_EVENT:
        _app_cmd_process_read_data_event();
        break;
      case APP_ACQ_PUSH_DATA_EVENT:
        _app_cmd_process_push_data_event();
        break;
      default:
        break;
      }
    }
  }
}

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize ACQ application
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void app_acq_init(void)
{
  osThreadDef(acq, _app_acq_thread_handler, osPriorityNormal, 1, osStackToBytes(2048));
  osMessageQDef(acq, 10, _U32);
  osTimerDef(acq_sense, _app_acq_sensing_timer_handler);
  osTimerDef(acq_push, _app_acq_pushing_timer_handler);

  memset(&ACQi_stMain, 0x00, sizeof(ACQi_stMain));
  ACQi_stMain.stThread = osThreadCreate(osThread(acq), NULL);
  ACQi_stMain.stQueue = osMessageCreate(osMessageQ(acq), ACQi_stMain.stThread);
  ACQi_stMain.stSensingTimer = osTimerCreate(osTimer(acq_sense), osTimerPeriodic, _NULL);
  osTimerStart(ACQi_stMain.stSensingTimer, APP_ACQ_SENSING_TIMER_PERIOD_MS);
  ACQi_stMain.stPushingTimer = osTimerCreate(osTimer(acq_push), osTimerPeriodic, _NULL);
  osTimerStart(ACQi_stMain.stPushingTimer, APP_ACQ_PUSHING_TIMER_PERIOD_MS);
}
