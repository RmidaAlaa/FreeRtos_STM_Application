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
 * @file pinout.h
 * @brief Pinout defintions header.
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PINOUT_H
#define __PINOUT_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Exported defines ----------------------------------------------------------*/
#define USART_TX_GPIO_Port GPIOA
#define USART_TX_Pin GPIO_PIN_2

#define USART_RX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3

#define LS1_PORT GPIOA
#define LS1_PIN GPIO_PIN_8

#define ETH_OTH1_PORT GPIOC
#define ETH_OTH1_PIN GPIO_PIN_0

#define ETH_OTH2_PORT GPIOA
#define ETH_OTH2_PIN GPIO_PIN_5

#define DHT_PORT GPIOA
#define DHT_PIN GPIO_PIN_9

#define RELAY_COMPRESSOR_PORT GPIOA
#define RELAY_COMPRESSOR_PIN GPIO_PIN_10

#define RELAY_FAN_PORT GPIOB
#define RELAY_FAN_PIN GPIO_PIN_3

#define RELAY_PUMP_PORT GPIOB
#define RELAY_PUMP_PIN GPIO_PIN_5

#define RELAY_EV1_PORT GPIOB
#define RELAY_EV1_PIN GPIO_PIN_4

#define RELAY_EV2_PORT GPIOB
#define RELAY_EV2_PIN GPIO_PIN_10

#define RELAY_EV3_PORT GPIOA
#define RELAY_EV3_PIN GPIO_PIN_4

#define RELAY_UV1_PORT GPIOB
#define RELAY_UV1_PIN GPIO_PIN_0

#define RELAY_UV2_PORT GPIOC
#define RELAY_UV2_PIN GPIO_PIN_1

#define ULN1_PORT GPIOC
#define ULN1_PIN GPIO_PIN_7

#define ULN2_PORT GPIOB
#define ULN2_PIN GPIO_PIN_6

#define ULN3_PORT GPIOA
#define ULN3_PIN GPIO_PIN_7

#define ULN4_PORT GPIOA
#define ULN4_PIN GPIO_PIN_6

#ifdef __cplusplus
}
#endif

#endif /* __PINOUT_H */
