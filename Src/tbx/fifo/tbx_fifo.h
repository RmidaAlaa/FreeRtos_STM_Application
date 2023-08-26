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
 * @file tbx_fifo.h
 * @brief FIFO toolbox header.
 */

#ifndef _TBX_FIFO_H_
#define _TBX_FIFO_H_

/* Includes -------------------------------------------------------------------------------------*/
#include "types.h"

/* Exported types -------------------------------------------------------------------------------*/
typedef struct
{
  _S32 i32Size;
  _S32 i32ReadPointer;
  volatile _S32 i32WritePointer;
  _U08* pu08Buffer;
}tbx_fifo_t;

/* Exported functions prototypes ----------------------------------------------------------------*/
_S32 tbx_fifo_init(tbx_fifo_t* pstFifo, _U08* pu08Buffer, _S32 i32Size);
_S32 tbx_fifo_reset(tbx_fifo_t* pstFifo);
_S32 tbx_fifo_get_count(tbx_fifo_t* pstFifo);
_S32 api_get_fifo_available(tbx_fifo_t* pstFifo);
void tbx_fifo_putc(tbx_fifo_t* pstFifo, _U08 u08Char);
_U08 tbx_fifo_getc(tbx_fifo_t* pstFifo);


#endif /* _TBX_FIFO_H_ */