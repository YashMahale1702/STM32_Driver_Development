/*
 * stm32f446xx_gpio.h
 *
 *  Created on: Mar 1, 2026
 *      Author: Yash
 */

#ifndef INC_STM32F446XX_GPIO_H_
#define INC_STM32F446XX_GPIO_H_

#include<stdint.h>
#include "stm32f446xx.h"

/****************************************** Structures ****************************************************/

/*configuration struct for user application*/
typedef struct{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinOPType;
	uint8_t GPIO_PinAltFuncMode;
}GPIO_InitTypeDef_t;


/*GPIO handle struct*/
typedef struct{
	GPIO_RegTypeDef_t *GPIOx;
	GPIO_InitTypeDef_t GPIO_Init;
}GPIO_HandleTypeDef_t;


/***************************************** GPIO specific Macros ************************************************/

/*@GPIO_MODES*/
#define GPIO_MODE_INPUT						(0U)
#define GPIO_MODE_OUTPUT					(1U)
#define GPIO_MODE_ALTERNATE					(2U)
#define GPIO_MODE_ANALOG					(3U)
#define GPIO_MODE_IT_FALLING				(4U)
#define GPIO_MODE_IT_RISING					(5U)
#define GPIO_MODE_IT_FALLING_RISING			(6U)

/*@GPIO_PUPD*/
#define GPIO_NO_PUPD						(0U)
#define GPIO_PULLUP							(1U)
#define GPIO_PULLDOWN						(2U)

/*@GPIO_SPEED*/
#define GPIO_SPEED_LOW						(0U)
#define GPIO_SPEED_MEDIUM					(1U)
#define GPIO_SPEED_FAST						(2U)
#define GPIO_SPEED_HIGH						(3U)

/*@GPIO_OPTYPE*/
#define GPIO_OPTYPE_PUSHPULL				(0U)
#define GPIO_OPTYPE_OPENDRAIN				(1U)

/*@GPIO_PIN_NUMBER*/
#define GPIO_PIN_0							(0U)
#define GPIO_PIN_1							(1U)
#define GPIO_PIN_2							(2U)
#define GPIO_PIN_3							(3U)
#define GPIO_PIN_4							(4U)
#define GPIO_PIN_5							(5U)
#define GPIO_PIN_6							(6U)
#define GPIO_PIN_7							(7U)
#define GPIO_PIN_8							(8U)
#define GPIO_PIN_9							(9U)
#define GPIO_PIN_10							(10U)
#define GPIO_PIN_11							(11U)
#define GPIO_PIN_12							(12U)
#define GPIO_PIN_13							(13U)
#define GPIO_PIN_14							(14U)
#define GPIO_PIN_15							(15U)

/* @ Alternate Function Modes */
#define AFMODE_0							(0U)
#define AFMODE_1							(1U)
#define AFMODE_2							(2U)
#define AFMODE_3							(3U)
#define AFMODE_4							(4U)
#define AFMODE_5							(5U)
#define AFMODE_6							(6U)
#define AFMODE_7							(7U)
#define AFMODE_8							(8U)
#define AFMODE_9							(9U)
#define AFMODE_10							(10U)
#define AFMODE_11							(11U)
#define AFMODE_12							(12U)
#define AFMODE_13							(13U)
#define AFMODE_14							(14U)
#define AFMODE_15							(15U))

/* For EXTI lines in SYSCFG modes */
#define PAx									(0U)
#define PBx									(1U)
#define PCx									(2U)
#define PDx									(3U)
#define PEx									(4U)
#define PFx									(5U)
#define PGx									(6U)


/* Button state */
#define BUTTON_PRESSED						GPIO_PIN_RESET
#define BUTTON_NOT_PRESSED					GPIO_PIN_SET
/*
 ********************************************* ALL APIs supported by GPIO Driver *******************************************
*/


/*
 clock control to the peripheral
*/
void GPIO_PeriClockControl(GPIO_RegTypeDef_t *GPIOx, uint8_t EnOrDi);


/*
 Init and De-Init
*/

void GPIO_Init(GPIO_HandleTypeDef_t *GPIO_Handle);
void GPIO_DeInit(GPIO_RegTypeDef_t *GPIOx);


/*
read and write operations
*/
uint8_t GPIO_ReadFromInputPin(GPIO_RegTypeDef_t *GPIOx, uint8_t pin);
uint16_t GPIO_ReadFromInputPort(GPIO_RegTypeDef_t *GPIOx);
void GPIO_WriteToOutputPin(GPIO_RegTypeDef_t *GPIOx, uint8_t pin, uint8_t value);
void GPIO_WriteToOutputPort(GPIO_RegTypeDef_t *GPIOx, uint16_t value);
void GPIO_TogglePin(GPIO_RegTypeDef_t *GPIOx, uint8_t pin);


/*
 *  IRQ config and handler
*/
void GPIO_IRQ_ITConfig(uint8_t IRQNumber, uint8_t EnOrDi);
void GPIO_IRQ_PrioConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void GPIO_IRQHandler(uint8_t PinNumber);


// Helper Functions
__attribute__((weak)) void GPIO_Interrupt_Callback(uint8_t PinNumber);
uint16_t GetPortvalueFromGPIOBaseAddr(GPIO_RegTypeDef_t *GPIOx);

#endif /* INC_STM32F446XX_GPIO_H_ */
