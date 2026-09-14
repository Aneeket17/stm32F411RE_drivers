# STM32F411 Register-Level Drivers

Bare-metal driver development for the STM32F411RE microcontroller using register-level programming based on "Mastering Microcontroller and Embedded Driver Development" on Udemy by FastBit Embedded Brain Academy

## Drivers Implemented

* GPIO
* SPI
* I2C
* UART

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

Logic analyzer output: [Testing I2C (Nack)](docs/images/I2C_nack.png)

## UART Features

* Polling transmission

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

| Driver | Status                       |
| ------ | ---------------------------- |
| GPIO   | Register configuration       |
|        | Input/output                 |
|        | Interrupt support            |
|        | Tested on hardware           |
| SPI    | Polling TX                   |
|        | Polling RX                   |
|        | Interrupt TX                 |
|        | Interrupt RX                 |
|        | Logic analyzer verification  |
| UART   | Polling TX                   |
| I2C    | Polling TX                   |
|        | Polling RX                   |
|        | Interrupt TX                 |
|        | Interrupt RX                 |

## Repository Structure

* `drivers/` - Peripheral driver source and header files
* `Src/` - Application code and test programs
* `Inc/` - Header files
* `Startup/` - Startup code and linker configuration
* `docs/` - Documentation and logic analyzer captures
 
