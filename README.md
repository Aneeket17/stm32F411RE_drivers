# STM32F411 Register-Level Drivers

Bare-metal driver development for the STM32F411RE microcontroller using register-level programming.

## Drivers Implemented

* GPIO
* SPI

## SPI Features

* Polling Transmission
* Polling Reception
* Interrupt Transmission
* Interrupt Reception

## Hardware Used

* STM32F411RE Nucleo Board
* Logic Analyzer

## Development Environment

* STM32CubeIDE
* C

## Project Goals

* Understand STM32 peripheral registers
* Develop reusable peripheral drivers
* Learn interrupt-driven communication
* Verify functionality using STM32Cube debugging tools and logic analyzer

## Current Status

| Driver | Status      |
| ------ | ----------- |
| GPIO   | Complete    |
| SPI    | In Progress |
| UART   | In Progress |
| I2C    | In Progress |

## Repository Structure

* `drivers/` - Peripheral driver source and header files
* `Src/` - Application code and test programs
* `Inc/` - Header files
* `Startup/` - Startup code and linker configuration
* `docs/` - Documentation and logic analyzer captures
 
