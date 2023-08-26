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
 * @file bsp_eth.c
 * @brief ETH driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_eth.h"

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
}bsp_eth_main_t;

/* Private function prototypes ------------------------------------------------------------------*/

/* Private variables ----------------------------------------------------------------------------*/
static bsp_eth_main_t ETHi_stMain;

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize ETH peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_eth_init(void)
{
  osSemaphoreDef(eth);
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = ETH_OTH1_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(ETH_OTH1_PORT, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = ETH_OTH2_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(ETH_OTH2_PORT, &GPIO_InitStruct);

  ETHi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(eth), 1);
}

/** ***********************************************************************************************
 * @brief      Read thermic signal
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_eth_read_temperature(bsp_eth_channel_t eChannel)
{
  _BOOL bValue = 0;

  switch(eChannel)
  {
  case BSP_ETH_OTH1:
    if(osOK == osSemaphoreWait(ETHi_stMain.stSemaphore, osWaitForever))
    {
      bValue = (GPIO_PIN_SET == HAL_GPIO_ReadPin(ETH_OTH1_PORT, ETH_OTH1_PIN));
      osSemaphoreRelease(ETHi_stMain.stSemaphore);
    }
    //bValue = 1;  /* FIXME: HW issue! Hardcoded to 1 */
    break;
  case BSP_ETH_OTH2:
    if(osOK == osSemaphoreWait(ETHi_stMain.stSemaphore, osWaitForever))
    {
      bValue = (GPIO_PIN_SET == HAL_GPIO_ReadPin(ETH_OTH2_PORT, ETH_OTH2_PIN));
      osSemaphoreRelease(ETHi_stMain.stSemaphore);
    }
    //bValue = 1; /* FIXME: HW issue! Hardcoded to 1 */
    break;
  default:
    bValue = 0;
    break;
  }
  return bValue;
}