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
 * @file bsp_adc.c
 * @brief ADC driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "bsp.h"
#include "cmsis_os.h"

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  ADC_HandleTypeDef stHandle;
  osSemaphoreId stSemaphore;
}bsp_adc_main_t;

/* Private function prototypes ------------------------------------------------------------------*/
static void _bsp_adc_select_channel(_U32 u32Channel);

/* Private variables ----------------------------------------------------------------------------*/
static bsp_adc_main_t ADCi_stMain;

/* Private functions ----------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      ADC MSP Initialization
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void HAL_ADC_MspInit(ADC_HandleTypeDef* hadc)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(hadc->Instance == ADC1)
  {
    /* Peripheral clock enable */
    __HAL_RCC_ADC1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**ADC1 GPIO Configuration
    PA0-WKUP     ------> ADC1_IN0
    PA1     ------> ADC1_IN1
    */
    GPIO_InitStruct.Pin = GPIO_PIN_0 | GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  }
}

/** ***********************************************************************************************
 * @brief      ADC MSP De-Initialization
 *             This function freeze the hardware resources used in this example
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void HAL_ADC_MspDeInit(ADC_HandleTypeDef* hadc)
{
  if(hadc->Instance == ADC1)
  {
    /* Peripheral clock disable */
    __HAL_RCC_ADC1_CLK_DISABLE();

    /**ADC1 GPIO Configuration
    PA0-WKUP     ------> ADC1_IN0
    PA1     ------> ADC1_IN1
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_0 | GPIO_PIN_1);
  }
}

/** ***********************************************************************************************
 * @brief      Select ADC channel
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static void _bsp_adc_select_channel(_U32 u32Channel)
{
	 ADC_ChannelConfTypeDef sConfig = {0};

  /* 
    Configure for the selected ADC regular channel its corresponding rank
    in the sequencer and its sample time.
  */
  sConfig.Channel = u32Channel;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_28CYCLES;
  HAL_ADC_ConfigChannel(&ADCi_stMain.stHandle, &sConfig);
}

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize the ADC peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_adc_init(void)
{
  osSemaphoreDef(adc);

  /*
    Configure the global features of the ADC
    (Clock, Resolution, Data Alignment and number of conversion)
  */
  ADCi_stMain.stHandle.Instance = ADC1;
  ADCi_stMain.stHandle.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
  ADCi_stMain.stHandle.Init.Resolution = ADC_RESOLUTION_12B;
  ADCi_stMain.stHandle.Init.ScanConvMode = DISABLE;
  ADCi_stMain.stHandle.Init.ContinuousConvMode = DISABLE;
  ADCi_stMain.stHandle.Init.DiscontinuousConvMode = DISABLE;
  ADCi_stMain.stHandle.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  ADCi_stMain.stHandle.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  ADCi_stMain.stHandle.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  ADCi_stMain.stHandle.Init.NbrOfConversion = 1;
  ADCi_stMain.stHandle.Init.DMAContinuousRequests = DISABLE;
  ADCi_stMain.stHandle.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  HAL_ADC_Init(&ADCi_stMain.stHandle);
  ADCi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(adc), 1);
}

/** ***********************************************************************************************
 * @brief      Read an ADC sample using polling method
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_U16 bsp_adc_read_sample(_U32 u32Channel)
{
  _U16 u16Sample = 0;

  if(osOK == osSemaphoreWait(ADCi_stMain.stSemaphore, osWaitForever))
  {
    if((ADC_CHANNEL_0 == u32Channel) || (ADC_CHANNEL_1 == u32Channel))
    {
      _bsp_adc_select_channel(u32Channel);
      HAL_ADC_Start(&ADCi_stMain.stHandle);
      HAL_ADC_PollForConversion(&ADCi_stMain.stHandle, 1000);
      u16Sample = HAL_ADC_GetValue(&ADCi_stMain.stHandle);
      HAL_ADC_Stop(&ADCi_stMain.stHandle);
    }
    osSemaphoreRelease(ADCi_stMain.stSemaphore);
  }
  return u16Sample;
}
