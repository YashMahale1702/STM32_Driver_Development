/*
 * stm32f446xx_gpio.c
 *
 *  Created on: Mar 1, 2026
 *      Author: Yash
 */
#include<stdint.h>
#include "stm32f446xx.h"




/* Init and De-Init*/
void GPIO_Init(GPIO_HandleTypeDef_t *GPIO_Handle){

	//	temp GPIOx port from the handle for easier access
	GPIO_RegTypeDef_t *GPIOx = GPIO_Handle->GPIOx;
	GPIO_InitTypeDef_t *GPIO_Init = &GPIO_Handle->GPIO_Init;

	// Enable the Peripheral clock
	GPIO_PeriClockControl(GPIOx, ENABLE);

	// if Mode is not Interrupt
	if(GPIO_Init->GPIO_PinMode <= GPIO_MODE_ANALOG){
		// Configure the MODE (Input, Output, Alternate, Analog)
		GPIOx->MODER &= ~(0x3 << (2 * GPIO_Init->GPIO_PinNumber));
		GPIOx->MODER |= (GPIO_Init->GPIO_PinMode << (2 * GPIO_Init->GPIO_PinNumber));
	}else{
		// Handle the Interrpt Mode

		if(GPIO_Init->GPIO_PinMode == GPIO_MODE_IT_FALLING){
			// Enable Falling Edge and disable the Rising if is it Enabled by-mistake
			EXTI->FTSR |= (0x1 << GPIO_Init->GPIO_PinNumber);
			EXTI->RTSR &= ~(0x1 << GPIO_Init->GPIO_PinNumber);
		}else if(GPIO_Init->GPIO_PinMode == GPIO_MODE_IT_RISING){
			// Enable Rising Edge
			EXTI->RTSR |= (0x1 << GPIO_Init->GPIO_PinNumber);
			EXTI->FTSR &= ~(0x1 << GPIO_Init->GPIO_PinNumber);
		}else{
			// Enable Both Falling & Rising Edge
			EXTI->FTSR |= (0x1 << GPIO_Init->GPIO_PinNumber);
			EXTI->RTSR |= (0x1 << GPIO_Init->GPIO_PinNumber);
		}

		// Local IT Enable -> via EXTI Controller
		// Configure the GPIO port selection in SYSCFG_EXTICR
		uint8_t idx = GPIO_Init->GPIO_PinNumber / 4;
		uint8_t PinNumber = GPIO_Init->GPIO_PinNumber % 4;
		uint16_t value = GetPortvalueFromGPIOBaseAddr(GPIOx);

		SYSCFG->EXTICR[idx] &= ~(0xF << (4 * PinNumber));
		SYSCFG->EXTICR[idx] |= (value << (4 * PinNumber));

		// Enable the EXTI Interrupt delivery using IMR
		EXTI->IMR |= (0x1 << GPIO_Init->GPIO_PinNumber);

	}

	// Configure the Speed
	GPIOx->OSPEEDR &= ~(0x3 << (2 * GPIO_Init->GPIO_PinNumber));
	GPIOx->OSPEEDR |= (GPIO_Init->GPIO_PinSpeed << (2 * GPIO_Init->GPIO_PinNumber));

	// Configure the Pull-up, Pull-down
	GPIOx->PUPDR &= ~(0x3 << (2 * GPIO_Init->GPIO_PinNumber));
	GPIOx->PUPDR |= (GPIO_Init->GPIO_PinPuPdControl << (2 * GPIO_Init->GPIO_PinNumber));

	// Configure the OutputType
	GPIOx->OTYPER &= ~(0x1 << (1 * GPIO_Init->GPIO_PinNumber));
	GPIOx->OTYPER |= (GPIO_Init->GPIO_PinOPType << (1 * GPIO_Init->GPIO_PinNumber));

	// Configure the Alternate Func.
	if(GPIO_Init->GPIO_PinMode == GPIO_MODE_ALTERNATE){
		// use Mod 8, as each port has from 8 Pins, in circular fashion, BitBumber 8 => should be transalted to 0
		uint8_t pinNumber = GPIO_Init->GPIO_PinNumber % 8;
		uint8_t array_Index = GPIO_Init->GPIO_PinNumber / 8;

		GPIOx->AFR[array_Index] &= ~(0xF << (4 * pinNumber)); // Clear
		GPIOx->AFR[array_Index] |= (GPIO_Init->GPIO_PinAltFuncMode << (4 * pinNumber));

	}

}


void GPIO_DeInit(GPIO_RegTypeDef_t *GPIOx){
	if(GPIOx == GPIOA){
		GPIOA_RESET();
	}
	else if(GPIOx == GPIOB){
		GPIOB_RESET();
	}
	else if(GPIOx == GPIOC){
		GPIOC_RESET();
	}
	else if(GPIOx == GPIOD){
		GPIOD_RESET();
	}
}



/* clock control to the peripheral*/
void GPIO_PeriClockControl(GPIO_RegTypeDef_t *GPIOx, uint8_t EnOrDi){

	// if Enable
	if(EnOrDi == ENABLE){

		// Enable the clock for the given GPIO port
		if(GPIOx == GPIOA){
			GPIOA_PCLK_EN();
		}
		else if(GPIOx == GPIOB){
			GPIOB_PCLK_EN();
		}
		else if(GPIOx == GPIOC){
			GPIOC_PCLK_EN();
		}
		else if(GPIOx == GPIOD){
			GPIOD_PCLK_EN();
		}
	}else{
		// Disable the clock, using similar macros but using CLEAR bit
	}
}



/* read and write operations*/
uint8_t GPIO_ReadFromInputPin(GPIO_RegTypeDef_t *GPIOx, uint8_t pin){
	return (uint8_t)((GPIOx->IDR >> pin) & 0x1);
}

uint16_t GPIO_ReadFromInputPort(GPIO_RegTypeDef_t *GPIOx){
	return (uint16_t)(GPIOx->IDR & 0xFFFF);
}

void GPIO_WriteToOutputPin(GPIO_RegTypeDef_t *GPIOx, uint8_t pin, uint8_t value){

//	GPIOx->ODR |= (value << pin);

	// write to bits
	if(value == GPIO_PIN_SET){
		GPIOx->BSRR |= (0x1 << pin);
	}else{
		GPIOx->BSRR |= (0x1 << (pin + 16));
	}
}

void GPIO_WriteToOutputPort(GPIO_RegTypeDef_t *GPIOx, uint16_t value){

	GPIOx->ODR &= ~(0xFFFF);
	GPIOx->ODR |= value;

}

void GPIO_TogglePin(GPIO_RegTypeDef_t *GPIOx, uint8_t pin){
	// using ODR
//	GPIOx->ODR ^= (0x1 << pin);

	// using BSRR
	// if it is set then Reset using (pin +16) else set using pin position
	if((GPIOx->ODR) & (0x1 << pin)){
		GPIOx->BSRR |= (0x1 << (pin + 16)); //Reset
	}else{
		GPIOx->BSRR |= (0x1 << pin); //Set
	}
}


/* IRQ config and handler*/
void GPIO_IRQ_ITConfig(uint8_t IRQNumber, uint8_t EnOrDi){

	// Enable or Disable the NVIC & set the Priority
	// NVIC_ISER0 : Interrupt Set-enable Registers
	// NVIC_ICER0 : Interrupt Clear-enable Registers

	uint8_t Reg_idx = IRQNumber / 32;
	uint8_t Reg_offset = IRQNumber % 32;


	//For Enable
	if(EnOrDi == ENABLE){
//		if(IRQNumber <=31 ){
//			NVIC_ISER0 |= (0x1 << IRQNumber);
//		}else if(IRQNumber >=32 && IRQNumber <= 63){
//			NVIC_ISER0 |= (0x1 << IRQNumber % 32);
//		}else if(IRQNumber >= 64 && IRQNumber <= 95){
//			NVIC_ISER0 |= (0x1 << IRQNumber % 64);
//		}

		*(NVIC_ISER + Reg_idx) |= (0x1 << (Reg_offset));
	}else{
//		if(IRQNumber <=31 ){
//			NVIC_ICER0 |= (0x1 << IRQNumber);
//		}else if(IRQNumber >=32 && IRQNumber <= 63){
//			NVIC_ICER0 |= (0x1 << IRQNumber % 32);
//		}else if(IRQNumber >= 64 && IRQNumber <= 95){
//			NVIC_ICER0 |= (0x1 << IRQNumber % 64);
//		}

		*(NVIC_ICER + Reg_idx) |= (0x1 << (Reg_offset));
	}
}

void GPIO_IRQ_PrioConfig(uint8_t IRQNumber, uint8_t IRQPriority){
	// IPR -> 0xE000E400 Interrupt Priority Registers

	uint8_t IPR_idx = IRQNumber / 4; // select the correct IPR
	uint8_t IPR_offset = IRQNumber % 4; // get the offset for the above register selected
	uint8_t NoOfBitsNotApplicable = 4;
	*(NVIC_IPR + IPR_idx) |= ((IRQPriority << NoOfBitsNotApplicable) << (8 * IPR_offset));

}

void GPIO_IRQHandler(uint8_t PinNumber){

	// if the Interrupt is called
	if((EXTI->PR >> PinNumber) & 0x1){
		// callback function
		GPIO_Interrupt_Callback(PinNumber);

		// clear the register, programatically for EXTI (set to 1)
		EXTI->PR |= (0x1 << PinNumber);
	}

}


__attribute__((weak)) void GPIO_Interrupt_Callback(uint8_t PinNumber){
	// Implement this func in main.c
}

// Helper Functions
uint16_t GetPortvalueFromGPIOBaseAddr(GPIO_RegTypeDef_t *GPIOx){
	if(GPIOx == GPIOA) return 0U;
	else if(GPIOx == GPIOB) return 1U;
	else if(GPIOx == GPIOC) return 2U;
	else if(GPIOx == GPIOD) return 3U;
	else if(GPIOx == GPIOE) return 4U;
	else if(GPIOx == GPIOE) return 5U;
	else if(GPIOx == GPIOF) return 6U;
	else if(GPIOx == GPIOG) return 7U;
	else return 8U;
}
