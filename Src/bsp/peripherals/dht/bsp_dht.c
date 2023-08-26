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
 * @file bsp_dht.c
 * @brief DHT driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "cmsis_os.h"
#include "bsp.h"
#include "bsp_dht.h"

/* Private defines ------------------------------------------------------------------------------*/
#define BSP_DHT_SENSOR_TYPE_IS_DHT11  /* BSP_DHT_SENSOR_TYPE_IS_DHT22 */
#define BSP_DHT_DHT11_WAIT_PERIOD_uS             18000          
#define BSP_DHT_COMMON_WAIT_PERIOD_uS            20
#define BSP_DHT_MAX_READ_RETRIES                 100000


/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osSemaphoreId stSemaphore;
}bsp_dht_main_t;

/* Private function prototypes ------------------------------------------------------------------*/
static _U32 _bsp_dht_dwt_delay_init(void);
static void _bsp_dht_delay(volatile _U32 u32Microseconds);
static void _bsp_dht_set_pin_output(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
static void _bsp_dht_set_pin_intput(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
static _U08 _bsp_dht_check_response(void);
static _U08 _bsp_dht_raw_read(void);
static void _bsp_dht_start(void);

/* Private variables ----------------------------------------------------------------------------*/
static bsp_dht_main_t DHTi_stMain;


/* Private functions ----------------------------------------------------------------------------*/
/** ***********************************************************************************************
 * @brief      Initialize delay control for DHT operations
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static _U32 _bsp_dht_dwt_delay_init(void)
{
  /* Disable TRC */
  CoreDebug->DEMCR &= ~CoreDebug_DEMCR_TRCENA_Msk; // ~0x01000000;
  /* Enable TRC */
  CoreDebug->DEMCR |=  CoreDebug_DEMCR_TRCENA_Msk; // 0x01000000;
  /* Disable clock cycle counter */
  DWT->CTRL &= ~DWT_CTRL_CYCCNTENA_Msk; //~0x00000001;
  /* Enable  clock cycle counter */
  DWT->CTRL |=  DWT_CTRL_CYCCNTENA_Msk; //0x00000001;
  /* Reset the clock cycle counter value */
  DWT->CYCCNT = 0;
  /* 3 NO OPERATION instructions */
  __ASM volatile ("NOP");
  __ASM volatile ("NOP");
  __ASM volatile ("NOP");
  /* Check if clock cycle counter has started */
  if(DWT->CYCCNT)
  {
    return 0; /*clock cycle counter started*/
  }
  else
  {
    return 1; /*clock cycle counter not started*/
  }
}

/** ***********************************************************************************************
 * @brief      Delay for some microseconds
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static void _bsp_dht_delay(volatile _U32 u32Microseconds)
{
  _U32 u32ClkCycleStart = DWT->CYCCNT;

  /* Go to number of cycles for system */
  u32Microseconds *= (HAL_RCC_GetHCLKFreq() / 1000000);
  /* Delay till end */
  while((DWT->CYCCNT - u32ClkCycleStart) < u32Microseconds);
}

/** ***********************************************************************************************
 * @brief      Configure GPIO as output
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static void _bsp_dht_set_pin_output(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = GPIO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);
}

/** ***********************************************************************************************
 * @brief      Configure GPIO as input
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static void _bsp_dht_set_pin_intput(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  GPIO_InitStruct.Pin = GPIO_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);
}

/** ***********************************************************************************************
 * @brief      Check response from DHT sensor
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static _U08 _bsp_dht_check_response(void)
{
  _U08 u08Response = 0;
  _U32 u32Retries = BSP_DHT_MAX_READ_RETRIES;

  _bsp_dht_delay(40);
  if(GPIO_PIN_RESET == HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN))
  {
    _bsp_dht_delay(80);
    u08Response = (GPIO_PIN_SET == HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN))?1:-1;
  }
  /* 
    Wait for the pin to go low or max retries reached
    (to avoid system stuck in case DHT sensor is unplugged)
  */
  while((GPIO_PIN_SET == HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN)) && u32Retries)
  {
    u32Retries--;
  }
  return u08Response;
}

/** ***********************************************************************************************
 * @brief      Read raw samples from DHT sensor
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static _U08 _bsp_dht_raw_read(void)
{
  _U08 i,j;
  _U32 u32Retries = BSP_DHT_MAX_READ_RETRIES;

  i = 0;
  for(j=0;j<8;j++)
  {
    /* 
      Wait for the pin to go high or max retries reached
      (to avoid system stuck in case DHT sensor is unplugged)
    */
    while((GPIO_PIN_RESET == HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN)) && u32Retries)
    {
      u32Retries--;
    }
    if(u32Retries)
    {
      _bsp_dht_delay(40);
      if(GPIO_PIN_RESET == HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN))
      {
        /* if the pin is low, write 0 */
        i &= ~(1<<(7-j));
      }
      else
      {
        /* if the pin is high, write 1 */
        i |= (1<<(7-j));
      }
      /* 
        Wait for the pin to go low or max retries reached
        (to avoid system stuck in case DHT sensor is unplugged)
      */
      u32Retries = BSP_DHT_MAX_READ_RETRIES;
      while((GPIO_PIN_SET == HAL_GPIO_ReadPin(DHT_PORT, DHT_PIN)) && u32Retries)
      {
        u32Retries--;
      }
    }
  }
  return i;
}

/** ***********************************************************************************************
 * @brief      Start DHT
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
static void _bsp_dht_start(void)
{
  _bsp_dht_dwt_delay_init();
  _bsp_dht_set_pin_output(DHT_PORT, DHT_PIN);
  HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_RESET);
#ifdef BSP_DHT_SENSOR_TYPE_IS_DHT11
  _bsp_dht_delay(BSP_DHT_DHT11_WAIT_PERIOD_uS);
#endif /* BSP_DHT_SENSOR_TYPE_IS_DHT11 */
  HAL_GPIO_WritePin(DHT_PORT, DHT_PIN, GPIO_PIN_SET);
  _bsp_dht_delay(BSP_DHT_COMMON_WAIT_PERIOD_uS);
  _bsp_dht_set_pin_intput(DHT_PORT, DHT_PIN);
}

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize DHT peripheral
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
void bsp_dht_init(void)
{
  osSemaphoreDef(dht);

  DHTi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(dht), 1);
}

/** ***********************************************************************************************
 * @brief      Read DHT data (temp + humidity)
 * @author     Kumulus Water
 * @retval     None
  ********************************************************************************************** */
void bsp_dht_read_data(bsp_dht_data_t *pstData)
{
  _U08 u08RhByte1;
  _U08 u08RhByte2;
  _U08 u08TempByte1;
  _U08 u08TempByte2;
  _U16 u16Sum;

  if(pstData)
  {
    if(osOK == osSemaphoreWait(DHTi_stMain.stSemaphore, osWaitForever))
    {
      _bsp_dht_start();
      if(_bsp_dht_check_response())
      {
        u08RhByte1 = _bsp_dht_raw_read();
        u08RhByte2 = _bsp_dht_raw_read();
        u08TempByte1 = _bsp_dht_raw_read();
        u08TempByte2 = _bsp_dht_raw_read();
        u16Sum = _bsp_dht_raw_read();
        if(u16Sum == (u08RhByte1+u08RhByte2+u08TempByte1+u08TempByte2))
        {
#ifdef BSP_DHT_SENSOR_TYPE_IS_DHT11
          pstData->fTemperature = u08TempByte1;
          pstData->fHumidity = u08RhByte1;
#else
          /* FIXME: What to do is DHT22 is used? */
#endif /* BSP_DHT_SENSOR_TYPE_IS_DHT11 */
        }
      }
      osSemaphoreRelease(DHTi_stMain.stSemaphore);
    }
  }
}
