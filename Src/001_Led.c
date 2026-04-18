/*
 * 001_Led.c
 *
 *  Created on: Mar 1, 2026
 *      Author: Yash
 */


#include "stm32f446xx.h"
#include "stm32f446xx_gpio.h"

// Create the handles
GPIO_HandleTypeDef_t LED_Handle;


void delay(){
	for(int i = 0; i < 10000000; i++);
}

int main(void)
{
	// Configure the PA5 (User LED) as Output
	LED_Handle.GPIOx = GPIOA;
	LED_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_5;
	LED_Handle.GPIO_Init.GPIO_PinMode = GPIO_MODE_OUTPUT;
	LED_Handle.GPIO_Init.GPIO_PinOPType = GPIO_OPTYPE_PUSHPULL;
	LED_Handle.GPIO_Init.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	LED_Handle.GPIO_Init.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;

	// Clock Enable
//	GPIO_PeriClockControl(GPIOA, ENABLE);

	// GPIO Init
	GPIO_Init(&LED_Handle);

	// Superloop
	while(1){
		// toggle LED
		GPIO_TogglePin(GPIOA, GPIO_PIN_5);
		delay();
	}

}
