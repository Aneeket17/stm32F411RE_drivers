/*
 * 008_spi_command_handling.c
 *
 *  Created on: Apr 11, 2026
 *      Author: joshi
 */

extern void initialise_monitor_handles();

#include "string.h"
#include "stm32f411xx.h"

//command codes
#define CMD_LED_CTRL		0x50
#define CMD_SENSOR_READ		0x51
#define CMD_LED_READ		0x52
#define CMD_PRINT			0x53
#define CMD_ID_READ			0x54

#define LED_ON		1
#define LED_OFF		0

// arduino analog pins
#define ANALOG_PIN0		0
#define ANALOG_PIN1		1
#define ANALOG_PIN2		2
#define ANALOG_PIN3		3
#define ANALOG_PIN4		4

// arduino LED
#define ARDUINO_LED 9


void SPI2_GPIOPinsInit(void)
{
	// PORT B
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
	SPIPins.GPIO_PinConfig.PinNumber = GPIO_PIN_14;
	GPIO_Init(&SPIPins);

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


uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if(ackbyte == 0xF5)
	{
		return 1;
	}
	return 0;
}

int main(void)
{

	initialise_monitor_handles();
	printf("Application is running\n");
	uint8_t dummy_write = 0xff;
	uint8_t dummy_read;
//	char my_data[] = "This data is sent by STM32";
	SPI2_GPIOPinsInit();
	printf("SPI initialized\n");
	SPI2_Peripherals_Init();
	GPIO_ButtonInit();
	SPI_SSOEConfig(SPI2, ENABLE);
	while(1)
	{
		while(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13));
		delay();
		// Enable SPI2 peripheral using CR1.SPE bit
		SPI_PeripheralControl(SPI2, ENABLE);

		// 1. CMD_LED_CTRL	<pin no 1>	<value 1>
		uint8_t commandcode = CMD_LED_CTRL;
		uint8_t ackbyte;
		uint8_t args[2];

		SPI_SendData(SPI2, &commandcode, 1);

		// dummy read to clear RXNE (cleared when read)
		SPI_ReceiveData(SPI2, &dummy_read, 1);

		// Send dummy bits (1 byte) while fetching response from slave
		SPI_SendData(SPI2, &dummy_write, 1);

		// read the ack byte received
		SPI_ReceiveData(SPI2, &ackbyte, 1);

		if(SPI_VerifyResponse(ackbyte))
		{
			// send arguments
			args[0] = ARDUINO_LED;
			args[1] = LED_ON;
			SPI_SendData(SPI2, args, 2);
		}
		// first send length information
//		uint8_t dataLen = strlen(my_data);
//		SPI_SendData(SPI2, &dataLen, 1);
//
//		// send data
//		for(int i = 0; i < dataLen; i++)
//		{
//		    SPI_SendData(SPI2, (uint8_t*)&my_data[i], 1);
//		}

		// make sure that SPI is not busy
		while(SPI_GetFlagStatus(SPI2, (1<<SPI_SR_BSY)));
		// Disable SPI2 peripheral using CR1.SPE bit1

		SPI_PeripheralControl(SPI2, DISABLE);
	}return 0;
}
