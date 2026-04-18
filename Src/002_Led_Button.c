/*
 * 002_Led_Button.c
 *
 *  Created on: Mar 1, 2026
 *      Author: Yash
 */

#include "stm32f446xx.h"
#include "stm32f446xx_gpio.h"

// Create the handles
GPIO_HandleTypeDef_t LED_Handle;
GPIO_HandleTypeDef_t BlueBtn_Handle;


void delay(){
	for(int i = 0; i < 100000; i++);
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

	// Configure PC13 (BLUE button) as Input
	BlueBtn_Handle.GPIOx = GPIOC;
	BlueBtn_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_13;
	BlueBtn_Handle.GPIO_Init.GPIO_PinMode = GPIO_MODE_INPUT;
	BlueBtn_Handle.GPIO_Init.GPIO_PinPuPdControl = GPIO_PULLUP; // Default input is Vcc
	BlueBtn_Handle.GPIO_Init.GPIO_PinOPType = GPIO_OPTYPE_PUSHPULL;
	BlueBtn_Handle.GPIO_Init.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;



	// Clock Enable
//	GPIO_PeriClockControl(GPIOA, ENABLE);
//	GPIO_PeriClockControl(GPIOC, ENABLE);

	// GPIO Init
	GPIO_Init(&LED_Handle);
	GPIO_Init(&BlueBtn_Handle);

	// Superloop
	while(1){
		// Turn LED when button is Pressed
		if(GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == BUTTON_PRESSED){
			GPIO_TogglePin(GPIOA, GPIO_PIN_5);
//			delay();
		}
	}
}
