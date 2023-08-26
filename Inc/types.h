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
 * @file types.h
 * @brief Project types defintion header.
 */

#ifndef _PROJECT_TYPES_
#define _PROJECT_TYPES_

typedef char                                     _CHAR;
typedef unsigned char                            _U08;
typedef signed char                              _S08;
typedef unsigned char                            _BOOL;
typedef unsigned short                           _U16;
typedef signed short                             _S16;
typedef unsigned long                            _U32;
typedef signed long                              _S32;
typedef unsigned long long                       _U64;
typedef signed long long                         _S64;
typedef float                                    _FLOAT;

#define _MIN(a,b)                                (((a)<(b))?(a):(b))
#define _MAX(a,b)                                (((a)>(b))?(a):(b))

#endif /* _PROJECT_TYPES_ */