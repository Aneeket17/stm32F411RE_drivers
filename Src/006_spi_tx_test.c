/*
 * 006_spi_tx_test.c
 *
 *  Created on: Mar 20, 2026
 *      Author: joshi
 */
#include "string.h"
#include "stm32f411xx.h"
/*
 * 1. use spi2 master mode
 * 2. sclk max: possible
 * Dff = 0 and 1
 *
 * Alternate Function 5
 * PB15 MOSI
 * PB14 MISO
 * PB13 SCLK
 * PB12 NSS
 */
void SPI2_GPIOPinsInit(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.PinAltFuncMode = 5;
	SPIPins.GPIO_PinConfig.PinOPType = GPIO_OUT_TYPE_PP;
	SPIPins.GPIO_PinConfig.PinPuPdControl = GPIO_PIN_NO_PUPD;
	SPIPins.GPIO_PinConfig.PinSpeed = GPIO_SPEED_FAST;

	// sclk
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_13;
	GPIO_Init(&SPIPins);

	// MOSI
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_15;
	GPIO_Init(&SPIPins);

	// MISO
//	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_14;
//	GPIO_Init(&SPIPins);

	// NSS
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
	GPIO_Init(&SPIPins);
}

void SPI2_Peripherals_Init(void)
{
	SPI_Handle_t SPI2_Handle;
	SPI2_Handle.pSPIx = SPI2;
	SPI2_Handle.SPI_Config.BusConfig = SPI_BUS_CONFIG_FD;
	SPI2_Handle.SPI_Config.DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2_Handle.SPI_Config.SclkSpeed = SPI_SCLK_SPEED_PRSC2; // 8 MHz
	SPI2_Handle.SPI_Config.DFF = SPI_DFF_8BIT;
	SPI2_Handle.SPI_Config.CPOL = SPI_CPOL_LOW;
	SPI2_Handle.SPI_Config.CPHA = SPI_CPHA_LOW;
	SPI2_Handle.SPI_Config.SSM = SPI_SSM_EN; // sw slave management enabled for NSS pin

	SPI_Init(&SPI2_Handle);

}

int main(void)
{
	char my_data[] = "This data is sent by STM32";
	SPI2_GPIOPinsInit();
	SPI2_Peripherals_Init();

	// this makes the NSS signal internally high and avoids MODF error
	SPI_SSIConfig(SPI2, ENABLE);
	// Enable SPI2 peripheral using CR1.SPE bit
	SPI_PeripheralControl(SPI2, ENABLE);
	SPI_SendData(SPI2, (uint8_t*)my_data, strlen(my_data));
	// Disable SPI2 peripheral using CR1.SPE bit
	SPI_PeripheralControl(SPI2, DISABLE);
	while(1);
	return 0;
}
