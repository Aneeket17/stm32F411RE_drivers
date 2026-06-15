/*
 * 001_toggle_led.c
 *
 *  Created on: Feb 23, 2026
 *      Author: joshi
 */

#include "stm32f411xx.h"

void delay(uint32_t some_num){

	for(uint32_t i = 0; i<some_num; i++);
}

int main(void){

	GPIO_Handle_t gpio_led;
	gpio_led.pGPIOx = GPIOA;
	gpio_led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_5;
	gpio_led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpio_led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpio_led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OUT_TYPE_PP;
	gpio_led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_NO_PUPD;

	GPIO_PeriClkControl(GPIOA, ENABLE);
	GPIO_Init(&gpio_led);

	while(1){
		GPIO_ToggleOutputPin(GPIOA, GPIO_PIN_5);
		delay(500000);
	}
	return 0;
}
