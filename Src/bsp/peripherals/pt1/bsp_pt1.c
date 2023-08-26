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
 * @file bsp_pt1.c
 * @brief PT1 driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_pt1.h"
#include "bsp_adc.h"

/* Private defines ------------------------------------------------------------------------------*/
#define BSP_PT1_CONVERT_SAMPLE_TO_PRESSURE(sample)  (((((sample) * 3.3) / 4096) - 0.488) * 250)

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
}bsp_pt1_main_t;

/* Private function prototypes ------------------------------------------------------------------*/

/* Private variables ----------------------------------------------------------------------------*/
static bsp_pt1_main_t PT1i_stMain;

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize PT1 peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_pt1_init(void)
{
  osSemaphoreDef(pt1);

  PT1i_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(pt1), 1);
}

/** ***********************************************************************************************
 * @brief      Read water pressure
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_U16 bsp_pt1_read_raw_sample(void)
{
  _U16 u16AdcSample;

  if(osOK == osSemaphoreWait(PT1i_stMain.stSemaphore, osWaitForever))
  {
    u16AdcSample = bsp_adc_read_sample(ADC_CHANNEL_0);
    osSemaphoreRelease(PT1i_stMain.stSemaphore);
  }
  else
  {
    u16AdcSample = 0;
  }
  return u16AdcSample;
}

/** ***********************************************************************************************
 * @brief      Compute pressure using ADW raw sample
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_FLOAT bsp_pt1_compute_pressure(_U16 u16AdcSample)
{
  return u16AdcSample?(_FLOAT)BSP_PT1_CONVERT_SAMPLE_TO_PRESSURE(u16AdcSample):0;
}
