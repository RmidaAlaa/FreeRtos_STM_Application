# FreeRTOS Smart Farm Firmware (STM32)

Firmware I wrote for a smart farm controller based on the STM32F410RB, using FreeRTOS.

## Features
- Acquisition task that reads water level, water pressure, temperature and humidity
- Command task that drives relays (AC motor, fan, pump, solenoid valves)
- Serial protocol to report sensor data, relay states, command results and firmware version

## Structure
- `Src/app` – application tasks (acquisition and commands)
- `Src/bsp` – board support, drivers and HAL
- `Src/tbx` – small utilities (FIFO, averaging, trace)
- `Test` – serial command test sequences

## Build
Open the project in STM32CubeIDE and build the **Debug** or **Release** configuration. Hardware config is in `KumulusMachineSTM32F410RBTx.ioc`.
