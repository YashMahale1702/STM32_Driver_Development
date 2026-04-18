/*
 * stm32f446xx_USART.h
 *
 *  Created on: Apr 4, 2026
 *      Author: Yash
 */

#ifndef INC_STM32F446XX_USART_H_
#define INC_STM32F446XX_USART_H_

#include<stdint.h>
#include"stm32f446xx.h"

typedef struct{
	uint8_t USART_Mode;
	uint8_t USART_Baud;
	uint8_t USART_WordLength;
	uint8_t USART_ParityControl;
	uint8_t USART_NoOfStopBits;
	uint8_t USART_HWFlowControl;
}USART_InitTypeDef_t;



typedef struct{
	USART_InitTypeDef_t USART_Init;
	USART_RegTypeDef_t *USARTx;

	// Buffers for RX and TX duing IT & DMA Mode
	uint8_t *RxBuffer;
	uint8_t *TxBuffer;
	uint8_t RxLen;
	uint8_t TxLen;
	uint8_t TxState;
	uint8_t RxState;
}USART_HandleTypeDef_t;

// Macros
#define USART_DEVICE_MODE_TX				(0U)
#define USART_DEVICE_MODE_RX				(1U)
#define USART_DEVICE_MODE_TX_AND_RX			(2U)

#define USART_WORDLENGTH_8					(0U)
#define USART_WORDLENGTH_9					(1U)

#define USART_PARITY_DISABLE				(0U)
#define USART_PARITY_EVEN					(1U)
#define USART_PARITY_ODD					(2U)

#define USART_STOP_BITS_0_5					(0U)
#define USART_STOP_BITS_1					(1U)
#define USART_STOP_BITS_1_5					(2U)
#define USART_STOP_BITS_2					(3U)

#define USART_HW_FLOW_CTRL_NONE    	0
#define USART_HW_FLOW_CTRL_CTS    	1
#define USART_HW_FLOW_CTRL_RTS    	2
#define USART_HW_FLOW_CTRL_CTS_RTS	3

#define USART_STD_BAUD_1200					1200
#define USART_STD_BAUD_2400					400
#define USART_STD_BAUD_9600					9600
#define USART_STD_BAUD_19200 				19200
#define USART_STD_BAUD_38400 				38400
#define USART_STD_BAUD_57600 				57600
#define USART_STD_BAUD_115200 				115200
#define USART_STD_BAUD_230400 				230400
#define USART_STD_BAUD_460800 				460800
#define USART_STD_BAUD_921600 				921600
#define USART_STD_BAUD_2M 					2000000
#define USART_STD_BAUD_3M 					3000000

// Mask for TXE and RXNE
#define USART_SR_TXE_MASK					(1 << USART_SR_TXE)
#define USART_SR_RXNE_MASK					(1 << USART_SR_RXNE)

#define USART_CR1_TXEIE_MASK				(1 << USART_CR1_TXEIE)
#define USART_CR1_RXNEIE_MASK				(1 << USART_CR1_RXNEIE)

// Baudrate register mask
#define USART_BRR_FRACTION_MASK				(((1 << USART_BRR_FRACTION_WIDTH) - 1) << USART_BRR_FRACTION)
#define USART_BRR_MANTISA_MASK				(((1 << USART_BRR_MANTISA_WIDTH) - 1) << USART_BRR_MANTISA)


#define USART_READY							(0U)
#define USART_BUSY_IN_TX					(1U)
#define USART_BUSY_IN_RX					(2U)


/*
 clock control to the peripheral
*/
void USART_PeriClockControl(USART_RegTypeDef_t *USARTx, uint8_t EnOrDi);

/*
 Init and De-Init
*/
void USART_Init(USART_HandleTypeDef_t *USART_Handle);
void USART_DeInit(USART_RegTypeDef_t *USARTx);

/*
read and write operations
*/
void USART_SendData(USART_RegTypeDef_t *USARTx, uint8_t *TxBuffer, uint32_t len);
void USART_ReceiveData(USART_RegTypeDef_t *USARTx, uint8_t *RxBuffer, uint32_t len);


/*
 *  IRQ config and handler
*/
void USART_IRQ_ITConfig(uint8_t IRQNumber, uint8_t EnOrDi);
void USART_IRQ_PrioConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void USART_IRQHandler(USART_HandleTypeDef_t *USART_handle);
void NVIC_USART_Enable(USART_RegTypeDef_t *USARTx);

void USART_SendData_IT(USART_HandleTypeDef_t *USART_Handle, uint8_t *TxBuffer, uint32_t len);
void USART_ReceiveData_IT(USART_HandleTypeDef_t *USART_Handle, uint8_t *RxBuffer, uint32_t len);

/*
 * Application callback
 */
void USART_ApplicationEventCallback(USART_HandleTypeDef_t *USART_Handle,uint8_t AppEv);

#endif /* INC_STM32F446XX_USART_H_ */
