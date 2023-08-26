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
 * @file bsp_eth.h
 * @brief ETH driver header.
 */

#ifndef _BSP_ETH_H_
#define _BSP_ETH_H_

/* Includes -------------------------------------------------------------------------------------*/
#include "bsp.h"

/* Exported types -------------------------------------------------------------------------------*/
typedef enum
{
  BSP_ETH_OTH1 = 0,
  BSP_ETH_OTH2,
  BSP_ETH_MAX
}bsp_eth_channel_t;

/* Exported functions prototypes ----------------------------------------------------------------*/
void bsp_eth_init(void);
_BOOL bsp_eth_read_temperature(bsp_eth_channel_t eChannel);

#endif /* _BSP_ETH_H_ */