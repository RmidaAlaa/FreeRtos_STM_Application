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
 * @file bsp_uln.c
 * @brief ULN driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_uln.h"

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
}bsp_uln_main_t;

/* Private function prototypes ------------------------------------------------------------------*/
static void bsp_uln_half_step(_U08 u08StepCount);

/* Private variables ----------------------------------------------------------------------------*/
static bsp_uln_main_t ULNi_stMain;

/* Private functions ----------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Execute a half-step
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static void bsp_uln_half_step(_U08 u08StepCount)
{
  if((u08StepCount < 9) && (u08StepCount > 0))
  {
    switch(u08StepCount)
    {
    case 1:
      /* IN1->1 IN2->0 IN3->0 IN4->0 */
      ULN1_PORT->BSRR|= (1<<7);  /* 7 is the pin number , BSRR set 7 high */
      ULN2_PORT->BSRR|= (1<<22); /* 22 is 16+6 , BSRR will set the pin low */
      ULN3_PORT->BSRR|= (1<<23);
      ULN4_PORT->BSRR|= (1<<22);
      osDelay(25);
      ULN1_PORT->BSRR|= (1<<23);
      break;
    case 2:
      /* IN1->1 IN2->1 IN3->0 IN4->0 */
      ULN1_PORT->BSRR|= (1<<7);
      ULN2_PORT->BSRR|= (1<<6);
      ULN3_PORT->BSRR|= (1<<23);
      ULN4_PORT->BSRR|= (1<<22);
      osDelay(25);
      ULN1_PORT->BSRR|= (1<<23);
      ULN2_PORT->BSRR|= (1<<22);
      break;
    case 3:
      /* IN1->0 IN2->1 IN3->0 IN4->0 */
      ULN1_PORT->BSRR|= (1<<23);
      ULN2_PORT->BSRR|= (1<<6);
      ULN3_PORT->BSRR|= (1<<23);
      ULN4_PORT->BSRR|= (1<<22);
      osDelay(25);
      ULN2_PORT->BSRR|= (1<<22);
      break;
    case 4:
      /* IN1->0 IN2->1 IN3->1 IN4->0 */
      ULN1_PORT->BSRR|= (1<<23);
      ULN2_PORT->BSRR|= (1<<6);
      ULN3_PORT->BSRR|= (1<<7);
      ULN4_PORT->BSRR|= (1<<22);
      osDelay(25);
      ULN2_PORT->BSRR|= (1<<22);
      ULN3_PORT->BSRR|= (1<<23);
      break;
    case 5:
      /* IN1->0 IN2->0 IN3->1 IN4->0 */
      ULN1_PORT->BSRR|= (1<<23);
      ULN2_PORT->BSRR|= (1<<22);
      ULN3_PORT->BSRR|= (1<<7);
      ULN4_PORT->BSRR|= (1<<22);
      osDelay(25);
      ULN3_PORT->BSRR|= (1<<23);
      break;
    case 6:
      /* IN1->0 IN2->0 IN3->1 IN4->1 */
      ULN1_PORT->BSRR|= (1<<23);
      ULN2_PORT->BSRR|= (1<<22);
      ULN3_PORT->BSRR|= (1<<7);
      ULN4_PORT->BSRR|= (1<<6);
      osDelay(25);
      ULN3_PORT->BSRR|= (1<<23);
      ULN4_PORT->BSRR|= (1<<22);
      break;
    case 7:
      /* IN1->0 IN2->0 IN3->0 IN4->1 */
      ULN1_PORT->BSRR|= (1<<23);
      ULN2_PORT->BSRR|= (1<<22);
      ULN3_PORT->BSRR|= (1<<23);
      ULN4_PORT->BSRR|= (1<<6);
      osDelay(25);
      ULN4_PORT->BSRR|= (1<22);
      break;
    case 8:
      /* IN1->1 IN2->0 IN3->0 IN4->1 */
      ULN1_PORT->BSRR|= (1<<7);
      ULN2_PORT->BSRR|= (1<<22);
      ULN3_PORT->BSRR|= (1<<23);
      ULN4_PORT->BSRR|= (1<<6);
      osDelay(25);
      ULN1_PORT->BSRR|= (1<23);
      ULN4_PORT->BSRR|= (1<22);
      break;
    default:
      break;
    }
  }
}

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize ULN peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_uln_init(void)
{
  osSemaphoreDef(uln);
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = ULN1_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(ULN1_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = ULN2_PIN;
  HAL_GPIO_Init(ULN2_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = ULN3_PIN;
  HAL_GPIO_Init(ULN3_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = ULN4_PIN;
  HAL_GPIO_Init(ULN4_PORT, &GPIO_InitStruct);

  ULNi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(uln), 1);
}

/** ***********************************************************************************************
 * @brief      CCW step drive
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_uln_ccw_drive_half_step(_U16 u16StepNumber)
{
  _BOOL bRetVal;
  _U16 u16SecondLoopCounter;
  _U08 u08LastCount;
  _U16 i, j;

  bRetVal = 0;
  if(osOK == osSemaphoreWait(ULNi_stMain.stSemaphore, osWaitForever))
  {
    if(u16StepNumber<=4096)
    {
      u16SecondLoopCounter = u16StepNumber / 8;
      u08LastCount = u16StepNumber % 8;
      for(j=0;j<u16SecondLoopCounter;j++)
      {
        for(i=1;i<=8;i++)
        {
          bsp_uln_half_step(i);
        }
      }
      if(u08LastCount)
      {
        for(i=1;i<u08LastCount;i++)
        {
          bsp_uln_half_step(i);
        }
      }
      bRetVal = 1;
    }
    osSemaphoreRelease(ULNi_stMain.stSemaphore);
  }
  return bRetVal;
}

/** ***********************************************************************************************
 * @brief      CW step drive
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_uln_cw_drive_half_step(_U16 u16StepNumber)
{
  _BOOL bRetVal;
  _U16 u16SecondLoopCounter;
  _U08 u08LastCount;
  _U16 i, j;

  bRetVal = 0;
  if(osOK == osSemaphoreWait(ULNi_stMain.stSemaphore, osWaitForever))
  {
    if(u16StepNumber<=4096)
    {
      u16SecondLoopCounter = u16StepNumber / 8;
      u08LastCount = u16StepNumber % 8;
      for(j=0;j<u16SecondLoopCounter;j++)
      {
        for(int i=8;i>0;i--)
        {
          bsp_uln_half_step(i);
        }
      }
      if(u08LastCount)
      {
        for(i=8;i>8-u08LastCount;i--)
        {
          bsp_uln_half_step(i);
        }
      }
      bRetVal = 1;
    }
    osSemaphoreRelease(ULNi_stMain.stSemaphore);
  }
  return bRetVal;
}

/** ***********************************************************************************************
 * @brief      CCW angle drive
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_uln_ccw_drive_angle(_U16 u16Angle)
{
  _U16 u16Mangle = u16Angle % 360;
  _U16 u16StepAngle = (u16Mangle * 4096) / 360;

  return bsp_uln_ccw_drive_half_step(u16StepAngle);
}

/** ***********************************************************************************************
 * @brief      CW angle drive
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_uln_cw_drive_angle(_U16 u16Angle)
{
  _U16 u16Mangle = u16Angle % 360;
  _U16 u16StepAngle = (u16Mangle * 4096) / 360;

  return bsp_uln_cw_drive_half_step(u16StepAngle);
}
