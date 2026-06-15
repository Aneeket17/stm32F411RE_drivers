/*
 * 002_led_button.c
 *
 *  Created on: Feb 23, 2026
 *      Author: joshi
 */

#include "stm32f411xx.h"

#define button_pressed 0

void delay(){

	for(uint32_t i = 0; i<500000; i++);
}

int main(void){

	//	LED configuration
	GPIO_Handle_t gpio_led, gpio_button;
	gpio_led.pGPIOx = GPIOA;
	gpio_led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_5;
	gpio_led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpio_led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpio_led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_TYPE_PP;
	gpio_led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_NO_PUPD;

	GPIO_PeriClkControl(GPIOA, ENABLE);
	GPIO_Init(&gpio_led);

	// user button configuration
	gpio_button.pGPIOx = GPIOC;
	gpio_button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
	gpio_button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	gpio_button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpio_button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_NO_PUPD;

	GPIO_PeriClkControl(GPIOC, ENABLE);
	GPIO_Init(&gpio_button);

	while(1){
		if(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == button_pressed)
		{
			delay(); 	// de-bounce
			GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_5);
		}
	}
	return 0;
}
