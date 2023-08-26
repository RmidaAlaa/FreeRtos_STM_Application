KumulusOneMachine
================

Contents
========

- [KumulusOneMachine](#kumulusonemachine)
- [Contents](#contents)
- [Overview](#overview)
- [Features](#features)
- [License](#license)
- [Build configurations](#build-configurations)
  - [Debug](#debug)
  - [Release](#release)

# Overview
KumulusOneMachine: embedded device that reads and pushes sensors data related to KumulusOne device.

# Features
- Report sensor data via serial link periodically (water level, water pressure, temperatures, humidity, thermic signals)  
- Execute relay commands (compressor, fan, pump, EVs, UVs, Motor)  
- Report relay current status via serial link  
- Report command results via serial link  
- Report software version via serial link  

# License
 
[MIT](https://choosealicense.com/licenses/mit/)

# Build configurations

## Debug
A “debug” configuration of your firmware/program is compiled with full symbolic debug information and no optimization.

## Release
A “release” configuration of your firmware/program does not contain symbolic debug information and is optimized for the firmware size or speed.
