
- [Overview](#overview)
- [Features](#features)
- [Build configurations](#build-configurations)
  - [Debug](#debug)
  - [Release](#release)
# Overview
This project provides an optimized implementation of FreeRTOS functionality and features tailored for a typical smart farm application.
# Features
- Report sensor data via serial link periodically (water level, water pressure, temperatures, humidity, thermic signals)  
- Execute relay commands (AC motor, fan, pump, EVs)  
- Report relay current status via serial link  
- Report command results via serial link  
- Report software version via serial link  

# Build configurations

## Debug
A “debug” configuration of your firmware/program is compiled with full symbolic debug information and no optimization.

## Release
A “release” configuration of your firmware/program does not contain symbolic debug information and is optimized for the firmware size or speed.
