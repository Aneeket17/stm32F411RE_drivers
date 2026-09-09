/*
 * 012_uart_tx.c
 *
 *  Created on: Sep 9, 2026
 *      Author: joshi
 */


#include<stdio.h>
#include<string.h>
#include "stm32f411xx.h"

char msg[1024] = "UART TX Testing!!!\n\r";

USART_Handle_t usart2_handle;

void USART2_Init(void)
{
	usart2_handle.pUSARTx = USART2;
	usart2_handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
	usart2_handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	usart2_handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
	usart2_handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	usart2_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	usart2_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	USART_Init(&usart2_handle);
}

void 	USART2_GPIOInit(void)
{
	GPIO_Handle_t usart_gpios;

	usart_gpios.pGPIOx = GPIOA;
	usart_gpios.GPIO_PinConfig.PinMode = GPIO_MODE_ALTFN;
	usart_gpios.GPIO_PinConfig.PinOPType = GPIO_OUT_TYPE_PP;
	usart_gpios.GPIO_PinConfig.PinPuPdControl = GPIO_PIN_PU;
	usart_gpios.GPIO_PinConfig.PinSpeed = GPIO_SPEED_FAST;
	usart_gpios.GPIO_PinConfig.PinAltFuncMode =7;

	//USART2 TX
	usart_gpios.GPIO_PinConfig.PinNumber  = GPIO_PIN_2;
	GPIO_Init(&usart_gpios);

	//USART2 RX
	usart_gpios.GPIO_PinConfig.PinNumber = GPIO_PIN_3;
	GPIO_Init(&usart_gpios);


}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GPIOBtn,GpioLed;

	//this is btn gpio configuration
	GPIOBtn.pGPIOx = GPIOA;
	GPIOBtn.GPIO_PinConfig.PinNumber = GPIO_PIN_0;
	GPIOBtn.GPIO_PinConfig.PinMode = GPIO_MODE_IN;
	GPIOBtn.GPIO_PinConfig.PinSpeed = GPIO_SPEED_FAST;
	GPIOBtn.GPIO_PinConfig.PinPuPdControl = GPIO_PIN_NO_PUPD;

	GPIO_Init(&GPIOBtn);

	//this is led gpio configuration
	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.PinNumber = GPIO_PIN_12;
	GpioLed.GPIO_PinConfig.PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.PinSpeed = GPIO_SPEED_FAST;
	GpioLed.GPIO_PinConfig.PinOPType = GPIO_OUT_TYPE_OD;
	GpioLed.GPIO_PinConfig.PinPuPdControl = GPIO_PIN_NO_PUPD;

	GPIO_PeriClkControl(GPIOD,ENABLE);

	GPIO_Init(&GpioLed);

}

void delay(void)
{
	for(uint32_t i = 0 ; i < 500000/2 ; i ++);
}


int main(void)
{

	GPIO_ButtonInit();

	USART2_GPIOInit();

    USART2_Init();

    USART_PeripheralControl(USART2,ENABLE);

    while(1)
    {
		//wait till button is pressed
		while( ! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_0) );

		//to avoid button de-bouncing related issues 200ms of delay
		delay();

		USART_SendData(&usart2_handle,(uint8_t*)msg,strlen(msg));

    }

	return 0;
}
