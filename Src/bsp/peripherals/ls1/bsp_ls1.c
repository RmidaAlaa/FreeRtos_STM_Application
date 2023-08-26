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
 * @file bsp_ls1.c
 * @brief LS1 driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_ls1.h"

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
}bsp_ls1_main_t;

/* Private function prototypes ------------------------------------------------------------------*/

/* Private variables ----------------------------------------------------------------------------*/
static bsp_ls1_main_t LS1i_stMain;

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize LS1 peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_ls1_init(void)
{
  osSemaphoreDef(ls1);
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = LS1_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(LS1_PORT, &GPIO_InitStruct);

  LS1i_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(ls1), 1);
}

/** ***********************************************************************************************
 * @brief      Read water level
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_BOOL bsp_ls1_read_water_level(void)
{
  _BOOL bValue;

  if(osOK == osSemaphoreWait(LS1i_stMain.stSemaphore, osWaitForever))
  {
    bValue = (GPIO_PIN_SET == HAL_GPIO_ReadPin(LS1_PORT, LS1_PIN));
    osSemaphoreRelease(LS1i_stMain.stSemaphore);
  }
  else
  {
    bValue = 0;
  }
  return bValue;
}