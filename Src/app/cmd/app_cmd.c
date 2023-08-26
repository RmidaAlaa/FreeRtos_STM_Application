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
 * @file app_cmd.c
 * @brief Command application.
 */

/* Includes -------------------------------------------------------------------------------------*/
#include <string.h>
#include "KumulusOneConfig.h"
#include "version.h"
#include "cmsis_os.h"
#include "app.h"
#include "bsp_uart.h"
#include "bsp_relay.h"
#include "bsp_uln.h"

/* Private defines ------------------------------------------------------------------------------*/
#define CMD_COMMAND_PARSE_EVENT                  0xCAFEFEED
#define CMD_COMMAND_EXECUTE_EVENT                0xBA5EBA11
#define CMD_MAX_COMMAND_LENGTH                   10
#ifdef KUMULUS_ONE_BACKEND_V2
#define APP_CMD_CR_CHAR                          '\r'
#define APP_CMD_OK                               "OK\r\n"
#define APP_CMD_OK_LEN                           (sizeof(APP_CMD_OK) - 1)
#define APP_CMD_ERROR                            "ERROR\r\n"
#define APP_CMD_ERROR_LEN                        (sizeof(APP_CMD_ERROR) - 1)
#define APP_CMD_ON                               "1\r\n"
#define APP_CMD_ON_LEN                           (sizeof(APP_CMD_ON) - 1)
#define APP_CMD_OFF                              "0\r\n"
#define APP_CMD_OFF_LEN                          (sizeof(APP_CMD_OFF) - 1)
#define CMD_SEND_FEEDBACK(result)                (bsp_uart_write((result)?APP_CMD_OK:APP_CMD_ERROR, (result)?APP_CMD_OK_LEN:APP_CMD_ERROR_LEN))
#define CMD_SEND_STATE(state)                    (bsp_uart_write((state)?APP_CMD_ON:APP_CMD_OFF, (state)?APP_CMD_ON_LEN:APP_CMD_OFF_LEN))
#endif /* KUMULUS_ONE_BACKEND_V2 */

/* Private types --------------------------------------------------------------------------------*/
typedef struct
{
  osThreadId stThread;
  osMessageQId stQueue;
#ifdef KUMULUS_ONE_BACKEND_V2
  _CHAR tcReceivedCmd[CMD_MAX_COMMAND_LENGTH];
  _U08 u08Index;
#else
  _CHAR cReceivedCmd;
#endif /* KUMULUS_ONE_BACKEND_V2 */
}app_cmd_main_t;

typedef struct
{
#ifdef KUMULUS_ONE_BACKEND_V2
  _CHAR tcCommandID[CMD_MAX_COMMAND_LENGTH];
#else
  _CHAR cCommandID;
#endif /* KUMULUS_ONE_BACKEND_V2 */
  void (*pf_command_handler_cb)(void);
}app_cmd_command_t;

/* Private function prototypes ------------------------------------------------------------------*/
static void _app_cmd_thread_handler(void const * argument);
static void _app_cmd_parse_command();
#ifdef KUMULUS_ONE_BACKEND_V2
static void _app_cmd_execute_command(_CHAR *tcCommandID);
#else
static void _app_cmd_execute_command(_CHAR cCommandID);
#endif /* KUMULUS_ONE_BACKEND_V2 */
static void _app_cmd_close_compressor_and_fan(void);
static void _app_cmd_open_compressor_and_fan(void);
static void _app_cmd_close_compressor(void);
static void _app_cmd_open_compressor(void);
static void _app_cmd_close_fan(void);
static void _app_cmd_open_fan(void);
static void _app_cmd_close_pump(void);
static void _app_cmd_open_pump(void);
static void _app_cmd_close_ev1(void);
static void _app_cmd_open_ev1(void);
static void _app_cmd_close_ev2(void);
static void _app_cmd_open_ev2(void);
static void _app_cmd_close_ev3(void);
static void _app_cmd_open_ev3(void);
static void _app_cmd_close_uv1(void);
static void _app_cmd_open_uv1(void);
static void _app_cmd_close_uv2(void);
static void _app_cmd_open_uv2(void);
static void _app_cmd_close_motor(void);
static void _app_cmd_open_motor(void);
#ifdef KUMULUS_ONE_BACKEND_V2
static void _app_cmd_read_compressor(void);
static void _app_cmd_read_fan(void);
static void _app_cmd_read_pump(void);
static void _app_cmd_read_ev1(void);
static void _app_cmd_read_ev2(void);
static void _app_cmd_read_ev3(void);
static void _app_cmd_read_uv1(void);
static void _app_cmd_read_uv2(void);
static void _app_cmd_read_version(void);
#endif

/* Private variables ----------------------------------------------------------------------------*/
static app_cmd_main_t CMDi_stMain;
static const app_cmd_command_t CMDi_tstCommands[] =
{
#ifdef KUMULUS_ONE_BACKEND_V2
  {"$COF=1\r", _app_cmd_close_compressor_and_fan},
  {"$COF=0\r", _app_cmd_open_compressor_and_fan},
  {"$COM=1\r", _app_cmd_close_compressor},
  {"$COM=0\r", _app_cmd_open_compressor},
  {"$COM=?\r", _app_cmd_read_compressor},
  {"$FAN=1\r", _app_cmd_close_fan},
  {"$FAN=0\r", _app_cmd_open_fan},
  {"$FAN=?\r", _app_cmd_read_fan},
  {"$PUM=1\r", _app_cmd_close_pump},
  {"$PUM=0\r", _app_cmd_open_pump},
  {"$PUM=?\r", _app_cmd_read_pump},
  {"$EV1=1\r", _app_cmd_close_ev1},
  {"$EV1=0\r", _app_cmd_open_ev1},
  {"$EV1=?\r", _app_cmd_read_ev1},
  {"$EV2=1\r", _app_cmd_close_ev2},
  {"$EV2=0\r", _app_cmd_open_ev2},
  {"$EV2=?\r", _app_cmd_read_ev2},
  {"$EV3=1\r", _app_cmd_close_ev3},
  {"$EV3=0\r", _app_cmd_open_ev3},
  {"$EV3=?\r", _app_cmd_read_ev3},
  {"$UV1=1\r", _app_cmd_close_uv1},
  {"$UV1=0\r", _app_cmd_open_uv1},
  {"$UV1=?\r", _app_cmd_read_uv1},
  {"$UV2=1\r", _app_cmd_close_uv2},
  {"$UV2=0\r", _app_cmd_open_uv2},
  {"$UV2=?\r", _app_cmd_read_uv2},
  {"$MOT=1\r", _app_cmd_close_motor},
  {"$MOT=0\r", _app_cmd_open_motor},
  {"$VER=?\r", _app_cmd_read_version}
#else
  {'o', _app_cmd_close_compressor_and_fan},
  {'O', _app_cmd_open_compressor_and_fan},
  {'c', _app_cmd_close_compressor},
  {'C', _app_cmd_open_compressor},
  {'f', _app_cmd_close_fan},
  {'F', _app_cmd_open_fan},
  {'p', _app_cmd_close_pump},
  {'P', _app_cmd_open_pump},
  {'w', _app_cmd_close_ev1},
  {'W', _app_cmd_open_ev1},
  {'s', _app_cmd_close_ev2},
  {'S', _app_cmd_open_ev2},
  {'a', _app_cmd_close_ev3},
  {'A', _app_cmd_open_ev3},
  {'v', _app_cmd_close_uv1},
  {'V', _app_cmd_open_uv1},
  {'k', _app_cmd_close_uv2},
  {'K', _app_cmd_open_uv2},
  {'x', _app_cmd_close_motor},
  {'X', _app_cmd_open_motor},
#endif /* KUMULUS_ONE_BACKEND_V2 */
};

/* Private functions ----------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Data received callback (from UART)
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void bsp_uart_rx_user_callback(void)
{
  osMessagePut(CMDi_stMain.stQueue, CMD_COMMAND_PARSE_EVENT, osNoWait);
}

/** ***********************************************************************************************
 * @brief      Parse command
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_parse_command(void)
{
  _CHAR cCommandID;
  _U32 u32Len = sizeof(cCommandID);

  bsp_uart_read(&cCommandID, &u32Len);
#ifdef KUMULUS_ONE_BACKEND_V2
  CMDi_stMain.tcReceivedCmd[CMDi_stMain.u08Index++] = cCommandID;
  if(APP_CMD_CR_CHAR == cCommandID)
  {
    CMDi_stMain.tcReceivedCmd[_MIN(CMDi_stMain.u08Index, sizeof(CMDi_stMain.tcReceivedCmd))] = '\0';
    CMDi_stMain.u08Index = 0;
    osMessagePut(CMDi_stMain.stQueue, CMD_COMMAND_EXECUTE_EVENT, osNoWait);
  }
#else
  _app_cmd_execute_command(cCommandID);
#endif /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Execute command
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
#ifdef KUMULUS_ONE_BACKEND_V2
static void _app_cmd_execute_command(_CHAR *tcCommandID)
#else
static void _app_cmd_execute_command(_CHAR cCommandID)
#endif /* KUMULUS_ONE_BACKEND_V2 */
{
  _U08 u08Idx;

  for(u08Idx=0; u08Idx<sizeof(CMDi_tstCommands)/sizeof(app_cmd_command_t); u08Idx++)
  {
#ifdef KUMULUS_ONE_BACKEND_V2
    if(0 == strncmp(CMDi_tstCommands[u08Idx].tcCommandID,
                    tcCommandID,
                    strnlen(CMDi_tstCommands[u08Idx].tcCommandID, CMD_MAX_COMMAND_LENGTH)))
#else
    if(CMDi_tstCommands[u08Idx].cCommandID == cCommandID)
#endif /* KUMULUS_ONE_BACKEND_V2 */
    {
      if(CMDi_tstCommands[u08Idx].pf_command_handler_cb)
      {
        CMDi_tstCommands[u08Idx].pf_command_handler_cb();
      }
    }
  }
}

/** ***********************************************************************************************
 * @brief      Close compressor and fan
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_compressor_and_fan(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  _BOOL bCompressorResult;
  _BOOL bFanResult;

  bCompressorResult = bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_CLOSE);
  bFanResult = bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_CLOSE);
  CMD_SEND_FEEDBACK(bCompressorResult && bFanResult);
#else
  bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_CLOSE);
  bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open compressor and fan
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_compressor_and_fan(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  _BOOL bCompressorResult;
  _BOOL bFanResult;

  bCompressorResult = bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_OPEN);
  bFanResult = bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_OPEN);
  CMD_SEND_FEEDBACK(bCompressorResult && bFanResult);
#else
  bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_OPEN);
  bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close compressor
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_compressor(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open compressor
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_compressor(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_COMPRESSOR, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close fan
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_fan(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */  
}

/** ***********************************************************************************************
 * @brief      Open fan
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_fan(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_FAN, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close pump
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_pump(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_PUMP, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_PUMP, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */  
}

/** ***********************************************************************************************
 * @brief      Open pump
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_pump(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_PUMP, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_PUMP, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */  
}

/** ***********************************************************************************************
 * @brief      Close EV1
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_ev1(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_EV1, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_EV1, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open EV1
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_ev1(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_EV1, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_EV1, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close EV2
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_ev2(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_EV2, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_EV2, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open EV2
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_ev2(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_EV2, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_EV2, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close EV3
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_ev3(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_EV3, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_EV3, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */  
}

/** ***********************************************************************************************
 * @brief      Open EV3
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_ev3(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_EV3, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_EV3, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close UV1
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_uv1(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_UV1, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_UV1, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open UV1
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_uv1(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_UV1, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_UV1, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close UV2
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_uv2(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_UV2, BSP_RELAY_CLOSE));
#else
  bsp_relay_execute(BSP_RELAY_UV2, BSP_RELAY_CLOSE);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open UV2
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_uv2(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_relay_execute(BSP_RELAY_UV2, BSP_RELAY_OPEN));
#else
  bsp_relay_execute(BSP_RELAY_UV2, BSP_RELAY_OPEN);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Close motor
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_close_motor(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2  
  CMD_SEND_FEEDBACK(bsp_uln_cw_drive_half_step(32));
#else
  bsp_uln_cw_drive_half_step(32);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

/** ***********************************************************************************************
 * @brief      Open motor
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_open_motor(void)
{
#ifdef KUMULUS_ONE_BACKEND_V2
  CMD_SEND_FEEDBACK(bsp_uln_ccw_drive_half_step(32));
#else
  bsp_uln_ccw_drive_half_step(32);
#endif  /* KUMULUS_ONE_BACKEND_V2 */
}

#ifdef KUMULUS_ONE_BACKEND_V2
/** ***********************************************************************************************
 * @brief      Read compressor state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_compressor(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_COMPRESSOR));
}

/** ***********************************************************************************************
 * @brief      Read fan state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_fan(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_FAN));
}

/** ***********************************************************************************************
 * @brief      Read pump state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_pump(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_PUMP));
}

/** ***********************************************************************************************
 * @brief      Read EV1 state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_ev1(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_EV1));
}

/** ***********************************************************************************************
 * @brief      Read EV2 state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_ev2(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_EV2));
}

/** ***********************************************************************************************
 * @brief      Read EV3 state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_ev3(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_EV3));
}

/** ***********************************************************************************************
 * @brief      Read UV1 state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_uv1(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_UV1));
}

/** ***********************************************************************************************
 * @brief      Read UV2 state
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_uv2(void)
{
  CMD_SEND_STATE(bsp_relay_read(BSP_RELAY_UV2));
}

/** ***********************************************************************************************
 * @brief      Read version
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_read_version(void)
{
  bsp_uart_write(KUMULUS_ONE_STM32_SW_VERSION, sizeof(KUMULUS_ONE_STM32_SW_VERSION) - 1);
  bsp_uart_write("\r\n", sizeof("\r\n") - 1);
}
#endif /* KUMULUS_ONE_BACKEND_V2 */

/** ***********************************************************************************************
 * @brief      CMD thread handler
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
static void _app_cmd_thread_handler(void const * argument)
{
  osEvent stEvent;

  /* Infinite loop */
  while(1)
  {
    stEvent = osMessageGet(CMDi_stMain.stQueue, osWaitForever);
    if(osEventMessage == stEvent.status)
    {
      switch(stEvent.value.v)
      {
      case CMD_COMMAND_PARSE_EVENT:
        _app_cmd_parse_command();
        break;
      case CMD_COMMAND_EXECUTE_EVENT:
#ifdef KUMULUS_ONE_BACKEND_V2
        _app_cmd_execute_command(CMDi_stMain.tcReceivedCmd);
#endif /* KUMULUS_ONE_BACKEND_V2 */
      default:
        break;
      }
    }
  }
}

/* Exported functions ---------------------------------------------------------------------------*/

/** ***********************************************************************************************
 * @brief      Initialize CMD application
 * @author     Jawhar KEBEILI (Sofiatech)
 * @retval     None
  ********************************************************************************************** */
void app_cmd_init(void)
{
  osThreadDef(cmd, _app_cmd_thread_handler, osPriorityNormal, 1, osStackToBytes(2048));
  osMessageQDef(cmd, 10, _U32);

  memset(&CMDi_stMain, 0x00, sizeof(CMDi_stMain));
  CMDi_stMain.stThread = osThreadCreate(osThread(cmd), NULL);
  CMDi_stMain.stQueue = osMessageCreate(osMessageQ(cmd), CMDi_stMain.stThread);
}
