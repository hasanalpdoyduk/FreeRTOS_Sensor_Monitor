# FreeRTOS Sensor Monitor

Multi-task real-time sensor monitoring and control system on STM32F4, built to demonstrate practical FreeRTOS task management, inter-task communication, and event handling.

## Hardware

- MCU: STM32F407VG (Cortex-M4, 168 MHz)
- Board: STM32F407VG-DISC1
- Sensor: BME280 (I2C1, temperature + humidity)
- Peripherals used: I2C1 (PB6/PB9), USART2, GPIO (LED/buzzer alarm)

## Architecture

Brief description of the firmware architecture: layers, state machines, data flow.
(To be filled in as stages are completed — sensor task, processing/threshold task, UART report task, alarm task, command parser task, error task.)

## Build

Project is managed via STM32CubeIDE (workspace kept outside this vault, see project `CLAUDE.md`). Build/flash through CubeIDE's own build system; Makefile/CLI workflow TBD if exported.

## Results

Key measurements, benchmark numbers, or observed behavior.
Serial output samples to be added as stages complete.

## References

- STM32F407 Reference Manual (RM0090)
- STM32F407 Datasheet
- BME280 Datasheet
- FreeRTOS Reference Manual
