/*
 * 003_Button_Interrupt.c
 *
 *  Created on: Mar 2, 2026
 *      Author: Yash
 */


#include "stm32f446xx.h"
#include "stm32f446xx_gpio.h"

// Create the handles
GPIO_HandleTypeDef_t LED_Handle;
GPIO_HandleTypeDef_t BlueBtn_Handle;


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

	// Configure PC13 (BLUE button) as Input
	BlueBtn_Handle.GPIOx = GPIOC;
	BlueBtn_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_13;
	BlueBtn_Handle.GPIO_Init.GPIO_PinMode = GPIO_MODE_IT_FALLING;
	BlueBtn_Handle.GPIO_Init.GPIO_PinOPType = GPIO_OPTYPE_PUSHPULL;
	BlueBtn_Handle.GPIO_Init.GPIO_PinPuPdControl = GPIO_PULLUP; // Default input is Vcc
	BlueBtn_Handle.GPIO_Init.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;



	// Clock Enable
//	GPIO_PeriClockControl(GPIOA, ENABLE);
//	GPIO_PeriClockControl(GPIOC, ENABLE);

	// GPIO Init
	GPIO_Init(&LED_Handle);
	GPIO_Init(&BlueBtn_Handle);


	// IRQ Enable
	GPIO_IRQ_ITConfig(IRQ_NO_EXTI10_15, ENABLE);
	GPIO_IRQ_PrioConfig(IRQ_NO_EXTI10_15, 15);

	// Superloop
	while(1){
		//
	}
}

void EXTI15_10_IRQHandler(void){
	// This function is automatically called when NVIC's Pending Register detects the IT

	// Call the peripheral specififc handler to check if that particular PIN was trigerred
	// Also use the callback to Implement the ISR
	GPIO_IRQHandler(GPIO_PIN_13);
}


void GPIO_Interrupt_Callback(uint8_t PinNumber){
	if(PinNumber == GPIO_PIN_13){
		// LED toggle
		GPIO_TogglePin(GPIOA, GPIO_PIN_5);
	}
}
