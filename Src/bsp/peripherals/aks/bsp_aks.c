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
 * @file bsp_aks.c
 * @brief AKS driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_aks.h"
#include "bsp_adc.h"

/* Private defines ------------------------------------------------------------------------------*/
#define BSP_AKS_TEMPERATURE_THRESHOLD            70
#define BSP_AKS_MAX_TEMPERATURE_VALUE            256
#define BSP_AKS_VREF_VALUE_V                     3.3

#define BSP_AKS_CONVERT_SAMPLE(sample)           (((sample) * (BSP_AKS_VREF_VALUE_V)) / 4096)
#define BSP_AKS_COMPUTE_TEMPERATURE_STAGE1(temp) (((temp) * 1000) / ((BSP_AKS_VREF_VALUE_V) - (temp)))
#define BSP_AKS_COMPUTE_TEMPERATURE_STAGE2(temp) (((temp) - 1000) * 0.256)

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
}bsp_aks_main_t;

/* Private function prototypes ------------------------------------------------------------------*/

/* Private variables ----------------------------------------------------------------------------*/
static bsp_aks_main_t AKSi_stMain;

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize AKS peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_aks_init(void)
{
  osSemaphoreDef(aks);

  AKSi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(aks), 1);
}

/** ***********************************************************************************************
 * @brief      Read raw ADC sample
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_U16 bsp_aks_read_raw_sample(void)
{
  _U16 u16AdcSample;

  if(osOK == osSemaphoreWait(AKSi_stMain.stSemaphore, osWaitForever))
  {
    u16AdcSample = bsp_adc_read_sample(ADC_CHANNEL_1);
    osSemaphoreRelease(AKSi_stMain.stSemaphore);
  }
  else
  {
    u16AdcSample = 0;
  }
  return u16AdcSample;
}

/** ***********************************************************************************************
 * @brief      Compute temperature using raw ADC sample
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_FLOAT bsp_aks_compute_temperature(_U16 u16AdcSample)
{
  _FLOAT fTemperature;

  if(u16AdcSample)
  {
    fTemperature = BSP_AKS_CONVERT_SAMPLE(u16AdcSample);
    fTemperature = BSP_AKS_COMPUTE_TEMPERATURE_STAGE1(fTemperature);
    fTemperature = BSP_AKS_COMPUTE_TEMPERATURE_STAGE2(fTemperature);
    if(fTemperature > BSP_AKS_TEMPERATURE_THRESHOLD)
    {
      fTemperature = BSP_AKS_MAX_TEMPERATURE_VALUE;
    }
  }
  else
  {
    fTemperature = 0;
  } 
  return fTemperature;
}
