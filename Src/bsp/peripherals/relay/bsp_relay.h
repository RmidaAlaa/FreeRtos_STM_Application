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
 * @file bsp_relay.h
 * @brief Relay driver header.
 */

#ifndef _BSP_RELAY_H_
#define _BSP_RELAY_H_

/* Includes -------------------------------------------------------------------------------------*/
#include "bsp.h"

/* Exported types -------------------------------------------------------------------------------*/
typedef enum
{
  BSP_RELAY_COMPRESSOR = 0,
  BSP_RELAY_FAN,
  BSP_RELAY_PUMP,
  BSP_RELAY_EV1,
  BSP_RELAY_EV2,
  BSP_RELAY_EV3,
  BSP_RELAY_UV1,
  BSP_RELAY_UV2,
  BSP_RELAY_DEVICE_MAX
}bsp_relay_device_t;

typedef enum
{
  BSP_RELAY_OPEN = 0,
  BSP_RELAY_CLOSE,
  BSP_RELAY_STATUS_MAX
}bsp_relay_status_t;

/* Exported functions prototypes ----------------------------------------------------------------*/
void bsp_relay_init(void);
_BOOL bsp_relay_execute(bsp_relay_device_t eDevice, bsp_relay_status_t eStatus);
bsp_relay_status_t bsp_relay_read(bsp_relay_device_t eDevice);

#endif /* _BSP_RELAY_H_ */