/*
 * 007_spi_tx_only.c
 *
 *  Created on: Mar 21, 2026
 *      Author: joshi
 */
// watch section 41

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
	SPI2_Handle.SPI_Config.SclkSpeed = SPI_SCLK_SPEED_PRSC8; // 2 MHz
	SPI2_Handle.SPI_Config.DFF = SPI_DFF_8BIT;
	SPI2_Handle.SPI_Config.CPOL = SPI_CPOL_LOW;
	SPI2_Handle.SPI_Config.CPHA = SPI_CPHA_LOW;
	SPI2_Handle.SPI_Config.SSM = SPI_SSM_DI; // sw slave management enabled for NSS pin

	SPI_Init(&SPI2_Handle);
}


void GPIO_ButtonInit(void)
{
	GPIO_Handle_t gpio_button;
	// user button configuration
	gpio_button.pGPIOx = GPIOC;
	gpio_button.GPIO_PinConfig.PinNumber = GPIO_PIN_13;
	gpio_button.GPIO_PinConfig.PinMode = GPIO_MODE_IN;
	gpio_button.GPIO_PinConfig.PinSpeed = GPIO_SPEED_FAST;
	gpio_button.GPIO_PinConfig.PinPuPdControl = GPIO_PIN_NO_PUPD;

	GPIO_Init(&gpio_button);
}

void delay(){

	for(uint32_t i = 0; i<500000; i++);
}

int main(void)
{
	char my_data[] = "ANIKET";
	SPI2_GPIOPinsInit();
	SPI2_Peripherals_Init();
	GPIO_ButtonInit();
	SPI_SSOEConfig(SPI2, ENABLE);
	while(1)
	{
		while(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13));
		delay();
		// Enable SPI2 peripheral using CR1.SPE bit
		SPI_PeripheralControl(SPI2, ENABLE);

		// first send length information
		uint8_t dataLen = strlen(my_data);
		SPI_SendData(SPI2, &dataLen, 1);

		//to send data
		SPI_SendData(SPI2,(uint8_t*)my_data,strlen(my_data));

		// make sure that SPI is not busy
		while(SPI_GetFlagStatus(SPI2, (1<<SPI_SR_BSY)));
		// Disable SPI2 peripheral using CR1.SPE bit1

		SPI_PeripheralControl(SPI2, DISABLE);
	}return 0;
}
