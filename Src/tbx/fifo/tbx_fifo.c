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
 * @file tbx_fifo.c
 * @brief FIFO toolbox.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include "KumulusOneConfig.h"
#include "types.h"
#include "tbx_fifo.h"

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize FIFO
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_S32 tbx_fifo_init(tbx_fifo_t* pstFifo, _U08* pu08Buffer, _S32 i32Size)
{
  _S32 iRetVal;

  if(pstFifo && pu08Buffer && i32Size)
  {
    pstFifo->i32ReadPointer = 0;
    pstFifo->i32WritePointer = 0;
    pstFifo->i32Size = i32Size;
    pstFifo->pu08Buffer = pu08Buffer;
    iRetVal = 0;
  }
  else
  {
    iRetVal = -1;
  }
  return iRetVal;
}

/** ***********************************************************************************************
 * @brief      Reset FIFO
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_S32 tbx_fifo_reset(tbx_fifo_t* pstFifo)
{
  _S32 iRetVal;

  if(pstFifo)
  {
    pstFifo->i32ReadPointer = 0;
    pstFifo->i32WritePointer = 0;
    iRetVal = 0;
  }
  else
  {
    iRetVal = -1;
  }
  return iRetVal;
}

/** ***********************************************************************************************
 * @brief      Get FIFO's count
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_S32 tbx_fifo_get_count(tbx_fifo_t* pstFifo)
{
  _S32 i32Count;
  _S32 i32ReadPointer;
  _S32 i32WritePointer;

  if(pstFifo)
  {
    i32ReadPointer = pstFifo->i32ReadPointer;
    i32WritePointer = pstFifo->i32WritePointer;
    i32Count = i32WritePointer - i32ReadPointer;
    if(i32WritePointer < i32ReadPointer)
    {
      i32Count += pstFifo->i32Size;
    }
  }
  else
  {
    i32Count = 0;
  }
  return i32Count;
}

/** ***********************************************************************************************
 * @brief      Check FIFO's availability
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_S32 api_get_fifo_available(tbx_fifo_t* pstFifo)
{
  return (pstFifo)?(pstFifo->i32Size - tbx_fifo_get_count(pstFifo) - 1):0;
}

/** ***********************************************************************************************
 * @brief      Put a char inside a FIFO
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
void tbx_fifo_putc(tbx_fifo_t* pstFifo, _U08 u08Char)
{
  if(pstFifo)
  {
    pstFifo->pu08Buffer[pstFifo->i32WritePointer++] = u08Char;
    if(pstFifo->i32WritePointer >= pstFifo->i32Size)
    {
      pstFifo->i32WritePointer = 0;
    }
  }
}

/** ***********************************************************************************************
 * @brief      Get FIFO content's count
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     0 if success, -1 if else
  ********************************************************************************************** */
_U08 tbx_fifo_getc(tbx_fifo_t* pstFifo)
{
  _U08 uiChar;

  if(pstFifo)
  {
    uiChar = pstFifo->pu08Buffer[pstFifo->i32ReadPointer++];
    if(pstFifo->i32ReadPointer >= pstFifo->i32Size)
    {
      pstFifo->i32ReadPointer = 0;
    }
  }
  else
  {
    uiChar = 0x00;
  }
  return uiChar;
}