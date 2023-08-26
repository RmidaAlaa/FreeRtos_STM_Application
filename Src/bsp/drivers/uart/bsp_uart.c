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
 * @file bsp_uart.c
 * @brief UART driver.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "bsp.h"
#include "cmsis_os.h"
#include "tbx_fifo.h"

/* Private definitions --------------------------------------------------------------------------*/
#define BSP_UART_EVT_TX_CPLT                     (1 << 0)
#define BSP_USART_MAX_FIFO_SIZE                  32
#define _bsp_uart_msp_init                       HAL_UART_MspInit
#define _bsp_uart_msp_deinit                     HAL_UART_MspDeInit
#define _bsp_uart2_irq_handler                   USART2_IRQHandler
#define _bsp_uart_rx_cplt_cb                     HAL_UART_RxCpltCallback
#define _bsp_uart_tx_cplt_cb                     HAL_UART_TxCpltCallback
#define _bsp_uart_error_cb                       HAL_UART_ErrorCallback

/* Private types --------------------------------------------------------------------------------*/
/** UART reception callback prototype */
typedef void (*pf_rx_cb_t)(void);

typedef struct
{
  UART_HandleTypeDef stHandle;
  tbx_fifo_t stRxFifo;
  _U08 tu08RxBuff[BSP_USART_MAX_FIFO_SIZE];
  _U08 u08RxByte;
  pf_rx_cb_t pf_data_received_cb;
  _U32 u32EventMask;
  osEventGId stEvents;
  osSemaphoreId stSemaphore;
}bsp_uart_main_t;

/* Private function prototypes ------------------------------------------------------------------*/
static _S32 _bsp_uart_read(_CHAR *pcData, _U32 *pu32Len);
static _S32 _bsp_uart_write(_CHAR *pcData, _U32 u32Len);

/* Private variables ----------------------------------------------------------------------------*/
static bsp_uart_main_t UARTi_stMain;

/* Private functions ----------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      UART MSP Initialization
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void _bsp_uart_msp_init(UART_HandleTypeDef* huart)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  if(huart->Instance == USART2)
  {
    /* Peripheral clock enable */
    __HAL_RCC_USART2_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    GPIO_InitStruct.Pin = USART_TX_Pin|USART_RX_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART2;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART2 interrupt Init */
    HAL_NVIC_SetPriority(USART2_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(USART2_IRQn);
  }
}

/** ***********************************************************************************************
 * @brief      UART MSP De-Initialization
 *             This function freeze the hardware resources used in this example
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void _bsp_uart_msp_deinit(UART_HandleTypeDef* huart)
{
  if(huart->Instance == USART2)
  {
    /* Peripheral clock disable */
    __HAL_RCC_USART2_CLK_DISABLE();

    /**USART2 GPIO Configuration
    PA2     ------> USART2_TX
    PA3     ------> USART2_RX
    */
    HAL_GPIO_DeInit(GPIOA, USART_TX_Pin | USART_RX_Pin);

    /* USART2 interrupt DeInit */
    HAL_NVIC_DisableIRQ(USART2_IRQn);
  }
}

/** ***********************************************************************************************
 * @brief      UART2 Interrupts Handler
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void _bsp_uart2_irq_handler(void)
{
  HAL_UART_IRQHandler(&UARTi_stMain.stHandle);
}

/** ***********************************************************************************************
 * @brief      UART2 RX Handler callback defined by user
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
__weak void bsp_uart_rx_user_callback(void)
{
}

/** ***********************************************************************************************
 * @brief      UART2 RX Handler
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void _bsp_uart_rx_cplt_cb(UART_HandleTypeDef *huart)
{
  tbx_fifo_putc(&UARTi_stMain.stRxFifo, UARTi_stMain.u08RxByte);
  HAL_UART_Receive_IT(&UARTi_stMain.stHandle, &UARTi_stMain.u08RxByte, 1);
  bsp_uart_rx_user_callback();
}

/** ***********************************************************************************************
 * @brief      UART2 TX Handler
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void _bsp_uart_tx_cplt_cb(UART_HandleTypeDef *huart)
{
  osEventSet(UARTi_stMain.stEvents, BSP_UART_EVT_TX_CPLT);
}

/** ***********************************************************************************************
 * @brief      UART2 Error Handler
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void _bsp_uart_error_cb(UART_HandleTypeDef *huart)
{
  __HAL_UART_CLEAR_PEFLAG(&UARTi_stMain.stHandle);
  __HAL_UART_CLEAR_FEFLAG(&UARTi_stMain.stHandle);
  __HAL_UART_CLEAR_NEFLAG(&UARTi_stMain.stHandle);
  __HAL_UART_CLEAR_OREFLAG(&UARTi_stMain.stHandle);
}

/** ***********************************************************************************************
 * @brief      Read data from UART
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
static _S32 _bsp_uart_read(_CHAR *pcData, _U32 *pu32Len)
{
  _S32 iRetVal;
  _U32 u32Count;
  _U08 u08Idx;

  if(pcData && pu32Len && *pu32Len)
  {
    u32Count = (_U32) tbx_fifo_get_count(&UARTi_stMain.stRxFifo);
    u32Count = (u32Count < *pu32Len)?u32Count:*pu32Len;
    if(u32Count)
    {
      *pu32Len = u32Count;
      for(u08Idx=0; u08Idx<u32Count; u08Idx++)
      {
        *(pcData++) = (_CHAR) tbx_fifo_getc(&UARTi_stMain.stRxFifo);
      }
      iRetVal = 0;
    }
    else
    {
      iRetVal = -1;
    }
  }
  else
  {
    iRetVal = -1;
  }
  return iRetVal;
}

/** ***********************************************************************************************
 * @brief      Write data into UART
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
static _S32 _bsp_uart_write(_CHAR *pcData, _U32 u32Len)
{
  _S32 iRetVal;

  if(pcData && u32Len)
  {
    HAL_UART_Transmit_IT(&UARTi_stMain.stHandle, (_U08*) pcData, (_U16) u32Len);
    osEventGet(UARTi_stMain.stEvents, BSP_UART_EVT_TX_CPLT, osEventOrConsume, 100);
    iRetVal = 0;
  }
  else
  {
    iRetVal = -1;
  }
  return iRetVal;
}

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize the UART peripheral
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_uart_init(void)
{
  osSemaphoreDef(uart);

  /* Create event-group */
  UARTi_stMain.stEvents = osEventCreate();
  /* Create semaphore */
  UARTi_stMain.stSemaphore = osSemaphoreCreate(osSemaphore(uart), 1);
  /* Initialize FIFO */
  tbx_fifo_init(&UARTi_stMain.stRxFifo, UARTi_stMain.tu08RxBuff, sizeof(UARTi_stMain.tu08RxBuff));
  /* Initialize UART */
  UARTi_stMain.stHandle.Instance = USART2;
  UARTi_stMain.stHandle.Init.BaudRate = 9600;
  UARTi_stMain.stHandle.Init.WordLength = UART_WORDLENGTH_8B;
  UARTi_stMain.stHandle.Init.StopBits = UART_STOPBITS_1;
  UARTi_stMain.stHandle.Init.Parity = UART_PARITY_NONE;
  UARTi_stMain.stHandle.Init.Mode = UART_MODE_TX_RX;
  UARTi_stMain.stHandle.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  UARTi_stMain.stHandle.Init.OverSampling = UART_OVERSAMPLING_16;
  HAL_UART_Init(&UARTi_stMain.stHandle);
  HAL_UART_Receive_IT(&UARTi_stMain.stHandle, &UARTi_stMain.u08RxByte, 1);
}

/** ***********************************************************************************************
 * @brief      Read data from UART
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_S32 bsp_uart_read(_CHAR *pcData, _U32 *pu32Len)
{
  _S32 iRetVal;

  if(osOK == osSemaphoreWait(UARTi_stMain.stSemaphore, osWaitForever))
  {
    iRetVal = _bsp_uart_read(pcData, pu32Len);
    osSemaphoreRelease(UARTi_stMain.stSemaphore);
  }
  else
  {
    iRetVal = -1;
  }
  return iRetVal;
}

/** ***********************************************************************************************
 * @brief      Write data into UART
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_S32 bsp_uart_write(_CHAR *pcData, _U32 u32Len)
{
  _S32 iRetVal;

  if(osOK == osSemaphoreWait(UARTi_stMain.stSemaphore, osWaitForever))
  {
    iRetVal = _bsp_uart_write(pcData, u32Len);
    osSemaphoreRelease(UARTi_stMain.stSemaphore);
  }
  else
  {
    iRetVal = -1;
  }
  return iRetVal;
}
