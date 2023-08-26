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
 * @file bsp_relay.c
 * @brief Relay driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include <string.h>
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_relay.h"

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
  bsp_relay_status_t teStatus[BSP_RELAY_DEVICE_MAX];
}bsp_relay_main_t;

/* Private function prototypes ------------------------------------------------------------------*/

/* Private variables ----------------------------------------------------------------------------*/
static bsp_relay_main_t RELAYi_stMain;

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize Relay peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_relay_init(void)
{
  osSemaphoreDef(relay);
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  memset(&RELAYi_stMain, 0, sizeof(RELAYi_stMain));

  GPIO_InitStruct.Pin = RELAY_COMPRESSOR_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(RELAY_COMPRESSOR_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_FAN_PIN;
  HAL_GPIO_Init(RELAY_FAN_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_PUMP_PIN;
  HAL_GPIO_Init(RELAY_PUMP_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_EV1_PIN;
  HAL_GPIO_Init(RELAY_EV1_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_EV2_PIN;
  HAL_GPIO_Init(RELAY_EV2_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_EV3_PIN;
  HAL_GPIO_Init(RELAY_EV3_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_UV1_PIN;
  HAL_GPIO_Init(RELAY_UV1_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = RELAY_UV2_PIN;
  HAL_GPIO_Init(RELAY_UV2_PORT, &GPIO_InitStruct);

  RELAY_COMPRESSOR_PORT->BSRR |= (1<<10);
  RELAY_FAN_PORT->BSRR        |= (1<<3);
  RELAY_PUMP_PORT->BSRR       |= (1<<5);
  RELAY_EV1_PORT->BSRR        |= (1<<4);
  RELAY_EV2_PORT->BSRR        |= (1<<10);
  RELAY_EV3_PORT->BSRR        |= (1<<4);
  RELAY_UV1_PORT->BSRR        |= (1<<0);
  RELAY_UV2_PORT->BSRR        |= (1<<1);

  RELAYi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(relay), 1);
}

/** ***********************************************************************************************
 * @brief      Execute relay action for a specified device
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_relay_execute(bsp_relay_device_t eDevice, bsp_relay_status_t eStatus)
{
  GPIO_PinState eState;
  _BOOL bRetVal;

  bRetVal = 0;
  if((eDevice < BSP_RELAY_DEVICE_MAX) && (eStatus < BSP_RELAY_STATUS_MAX))
  {
    if(osOK == osSemaphoreWait(RELAYi_stMain.stSemaphore, osWaitForever))
    {
      eState = (BSP_RELAY_OPEN == eStatus)?GPIO_PIN_RESET:GPIO_PIN_SET;
      switch(eDevice)
      {
      case BSP_RELAY_COMPRESSOR:
        HAL_GPIO_WritePin(RELAY_COMPRESSOR_PORT, RELAY_COMPRESSOR_PIN, eState);
        break;
      case BSP_RELAY_FAN:
        HAL_GPIO_WritePin(RELAY_FAN_PORT, RELAY_FAN_PIN, eState);
        break;
      case BSP_RELAY_PUMP:
        HAL_GPIO_WritePin(RELAY_PUMP_PORT, RELAY_PUMP_PIN, eState);
        break;
      case BSP_RELAY_EV1:
        HAL_GPIO_WritePin(RELAY_EV1_PORT, RELAY_EV1_PIN, eState);
        break;
      case BSP_RELAY_EV2:
        HAL_GPIO_WritePin(RELAY_EV2_PORT, RELAY_EV2_PIN, eState);
        break;
      case BSP_RELAY_EV3:
        HAL_GPIO_WritePin(RELAY_EV3_PORT, RELAY_EV3_PIN, eState);
        break;
      case BSP_RELAY_UV1:
        HAL_GPIO_WritePin(RELAY_UV1_PORT, RELAY_UV1_PIN, eState);
        break;
      case BSP_RELAY_UV2:
        HAL_GPIO_WritePin(RELAY_UV2_PORT, RELAY_UV2_PIN, eState);
        break;
      default:
        break;
      }
      RELAYi_stMain.teStatus[eDevice] = eState;
      osSemaphoreRelease(RELAYi_stMain.stSemaphore);
      bRetVal = 1;
    }
  }
  return bRetVal;
}

/** ***********************************************************************************************
 * @brief      Read relay status for a specified device
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
bsp_relay_status_t bsp_relay_read(bsp_relay_device_t eDevice)
{
  bsp_relay_status_t eStatus;

  if(eDevice < BSP_RELAY_DEVICE_MAX)
  {
    eStatus = RELAYi_stMain.teStatus[eDevice];
  }
  else
  {
    eStatus = BSP_RELAY_STATUS_MAX;
  }
  return eStatus;
}
