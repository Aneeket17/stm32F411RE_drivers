# STM32F411 Register-Level Drivers

Bare-metal driver development for the STM32F411RE microcontroller using register-level programming.

## Drivers Implemented

* GPIO
* SPI

## SPI Features

* Polling transmission
* Polling reception
* Interrupt transmission
* Interrupt reception

Logic analyzer output: [SPI master send polling mode](docs/images/SPI_master_data_tx_polling.png)

## I2C Features

* Polling transmission
* Polling reception
* Interrupt transmission and reception

Logic analyzer output: [Received Nack while testing I2C](docs/images/I2C_nack.png)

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
| SPI    | Complete    |
| UART   | In Progress |
| I2C    | Complete    |

## Repository Structure

* `drivers/` - Peripheral driver source and header files
* `Src/` - Application code and test programs
* `Inc/` - Header files
* `Startup/` - Startup code and linker configuration
* `docs/` - Documentation and logic analyzer captures
 
