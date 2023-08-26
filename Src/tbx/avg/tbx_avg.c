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
 * @file tbx_avg.c
 * @brief Averaging toolbox.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "tbx_avg.h"

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Calculate the moving average
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
_U16 tbx_avg_calculate_moving_average(_U16 *pu16DataArray,
                                      _U32 *pu32Sum,
                                      _U08 u08Position,
                                      _U08 u08DataCount,
                                      _U16 u16NewValue)
{
  _U16 u16MovingAVg;

  if(pu16DataArray && pu32Sum && u08DataCount)
  {
    /* Subtract the oldest number from the prev sum, add the new number */
    *pu32Sum = *pu32Sum - (_U32) pu16DataArray[u08Position] + u16NewValue;
    /* Assign the u16NewValue to the u08Position in the array */
    pu16DataArray[u08Position] = u16NewValue;
    /* Divide by the data count */
    u16MovingAVg = (_U16) (*pu32Sum / u08DataCount);
  }
  else
  {
    u16MovingAVg = 0;
  }
  return u16MovingAVg;
}

