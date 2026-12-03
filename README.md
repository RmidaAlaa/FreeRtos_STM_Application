# FreeRTOS Smart Farm Controller (STM32F410RB)

Firmware I developed for a smart farm / water-generation controller based on the STM32F410RB, running FreeRTOS. It reads the sensors, drives the relays and talks to a host computer over a simple serial protocol.

## Features

- **Acquisition task** – samples sensors every 100 ms (water level, water pressure, temperature, humidity) and sends the data every 2 s
- **Command task** – parses serial commands and drives relays: compressor, fan, pump, solenoid valves (EV1–EV3), UV lamps and motor
- **Feedback** – replies with the command result, the relay state, or the firmware version
- **Layered design** – application, board support package (BSP) and toolbox modules are kept separate

## Hardware

- STM32F410RB (NUCLEO-F410RB or custom board)
- Analog sensors on the ADC
- Relay board for actuators
- UART link to the host (9600 baud)

## Serial Protocol

Commands use the format `$XXX=V` followed by a carriage return (`\r`).

| Device | Command | On (`0`) / Off (`1`) / Read (`?`) |
|--------|---------|---------------------------------|
| Compressor | `$COM` | `$COM=0` / `$COM=1` / `$COM=?` |
| Fan | `$FAN` | `$FAN=0` / `$FAN=1` / `$FAN=?` |
| Pump | `$PUM` | `$PUM=0` / `$PUM=1` / `$PUM=?` |
| Valves | `$EV1`, `$EV2`, `$EV3` | same pattern |
| UV lamps | `$UV1`, `$UV2` | same pattern |
| Motor | `$MOT` | `$MOT=0` / `$MOT=1` |
| Compressor + Fan | `$COF` | `$COF=0` / `$COF=1` |
| Firmware version | `$VER` | `$VER=?` |

Ready-made command sets for testing are in `Test/`.

## Project Structure

```
├── Inc/                 # Config headers: FreeRTOS, pinout, version
├── Src/
│   ├── app/
│   │   ├── acq/         # Sensor acquisition task
│   │   └── cmd/         # Command parsing and execution task
│   ├── bsp/             # Board support: ADC and UART drivers, HAL, peripherals
│   ├── main/            # main.c and startup code
│   ├── mw/              # Middleware (FreeRTOS)
│   └── tbx/             # Utilities: FIFO, averaging, trace
├── Test/                # Serial test sequences
└── KumulusMachineSTM32F410RBTx.ioc   # STM32CubeMX configuration
```

## Build and Flash

1. Open the project in **STM32CubeIDE**.
2. Choose a build configuration:
   - **Debug** – full debug symbols, no optimization
   - **Release** – optimized for size and speed
3. Build the project.
4. Connect the board through ST-LINK and flash it with **Run** or **Debug**.

To test, open a serial terminal at **9600 baud** and send the commands above.

## Author

**Ala Rmida** – [GitHub](https://github.com/RmidaAlaa)
