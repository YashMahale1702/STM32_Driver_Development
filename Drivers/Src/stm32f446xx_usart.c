/*
 * stm32f446xx_usart.c
 *
 *  Created on: Apr 4, 2026
 *      Author: Yash
 */

#include "stm32f446xx_usart.h"

/*
 clock control to the peripheral
*/
void USART_PeriClockControl(USART_RegTypeDef_t *USARTx, uint8_t EnOrDi){
	// if Enable
	if(EnOrDi == ENABLE){
		// Enable the clock for the given GPIO port
		if(USARTx == USART1){
			USART1EN_PCLK_EN();
		}else if(USARTx == USART2){
			USART2EN_PCLK_EN();
		}else if(USARTx == USART3){
			USART3EN_PCLK_EN();
		}else if(USARTx == UART4){
			UART4EN_PCLK_EN();
		}else if(USARTx == UART5){
			UART5EN_PCLK_EN();
		}else if(USARTx == USART6){
			USART6EN_PCLK_EN();
		}
	}else{
		// Disable the clock, using similar macros but using CLEAR bit
	}
}

/*
 Init and De-Init
*/
void USART_Init(USART_HandleTypeDef_t *USART_Handle){
	USART_RegTypeDef_t	*USARTx = USART_Handle->USARTx;
	USART_InitTypeDef_t	*USART_Init = &USART_Handle->USART_Init;

	// Enable Peripheral clock
	USART_PeriClockControl(USARTx, ENABLE);


	// Wordlength
	USARTx->CR1 &= ~(1 << USART_CR1_WORDLENGTH);
	USARTx->CR1 |= (USART_Init->USART_WordLength << USART_CR1_WORDLENGTH);

	//Parity
	if(USART_Init->USART_ParityControl == USART_PARITY_DISABLE){
		USARTx->CR1 &= ~(1 << USART_CR1_PARITY);
	}else if(USART_Init->USART_ParityControl == USART_PARITY_EVEN){
		// Enable Parity
		USARTx->CR1 |= (1 << USART_CR1_PARITY);
		// select Even
		USARTx->CR1 |= (0 << USART_CR1_PARITY_SELECTION);
	}else if(USART_Init->USART_ParityControl == USART_PARITY_ODD){
		// Enable Parity
		USARTx->CR1 |= (1 << USART_CR1_PARITY);
		// select odd
		USARTx->CR1 |= (1 << USART_CR1_PARITY_SELECTION);
	}

	if(USART_Init->USART_Mode == USART_DEVICE_MODE_TX){
		// Transmitter Enable
		USARTx->CR1 |= (1 << USART_CR1_TE);
	}else if(USART_Init->USART_Mode == USART_DEVICE_MODE_RX){
		// Receiver Enable
		USARTx->CR1 |= (1 << USART_CR1_RE);
	}else if(USART_Init->USART_Mode == USART_DEVICE_MODE_TX_AND_RX){
		USARTx->CR1 |= (1 << USART_CR1_TE);
		USARTx->CR1 |= (1 << USART_CR1_RE);
	}

	// Stop bits
	USARTx->CR2 &= ~(1 << USART_CR2_STOP_BITS);
	USARTx->CR2 |= (USART_Init->USART_NoOfStopBits << USART_CR2_STOP_BITS);

	//hardware Flow control
	if(USART_Init->USART_HWFlowControl == USART_HW_FLOW_CTRL_NONE){
		USARTx->CR3 &= ~(1 << USART_CR3_CTS);
		USARTx->CR3 &= ~(1 << USART_CR3_RTS);
	}else if(USART_Init->USART_HWFlowControl == USART_HW_FLOW_CTRL_NONE){
		USARTx->CR3 |= (1 << USART_CR3_RTS);
	}else if(USART_Init->USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS){
		USARTx->CR3 |= (1 << USART_CR3_CTS);
	}else if(USART_Init->USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS){
		USARTx->CR3 |= (1 << USART_CR3_CTS);
		USARTx->CR3 |= (1 << USART_CR3_RTS);
	}

	//set baud rate
	USARTx->BRR &= ~(0x0000FFFF);





	// Enable the peripheral
	USARTx->CR1 |= (1 << USART_CR1_ENABLE);

}

void USART_DeInit(USART_RegTypeDef_t *USARTx){
	if(USARTx == USART1){
		USART1_RESET();
	}else if(USARTx == USART2){
		USART2_RESET();
	}else if(USARTx == USART3){
		USART3_RESET();
	}else if(USARTx == UART4){
		UART4_RESET();
	}else if(USARTx == UART5){
		UART5_RESET();
	}else if(USARTx == USART6){
		USART6_RESET();
	}
}

/*
read and write operations
*/
void USART_SendData(USART_RegTypeDef_t *USARTx, uint8_t *TxBuffer, uint32_t len){

	while(len > 0){
		// Wait while TXE flag not set
		while(!(USARTx->SR & USART_SR_TXE_MASK)){
			// timeout if required
		}

		// Send the Data
		*TxBuffer = USARTx->DR;
		TxBuffer++;
		len--;
	}

	// wait until TC is not set to 1
	while(!(USARTx->SR & USART_SR_TC));
}

void USART_ReceiveData(USART_RegTypeDef_t *USARTx, uint8_t *RxBuffer, uint32_t len){

	while(len > 0){
		// Wait while RXXE flag not set
		while(!(USARTx->SR & USART_SR_RXNE_MASK)){
			// timeout if required
		}

		// Send the Data
		USARTx->DR = *RxBuffer;
		RxBuffer++;
		len--;
	}
}


/*
 *  IRQ config and handler
*/
void USART_IRQ_ITConfig(uint8_t IRQNumber, uint8_t EnOrDi){

	// Enable or Disable the NVIC & set the Priority
	// NVIC_ISER0 : Interrupt Set-enable Registers
	// NVIC_ICER0 : Interrupt Clear-enable Registers

	uint8_t Reg_idx = IRQNumber / 32;
	uint8_t Reg_offset = IRQNumber % 32;


	//For Enable
	if(EnOrDi == ENABLE){
		*(NVIC_ISER + Reg_idx) |= (0x1 << (Reg_offset));
	}else{
		*(NVIC_ICER + Reg_idx) |= (0x1 << (Reg_offset));
	}
}

void USART_IRQ_PrioConfig(uint8_t IRQNumber, uint8_t IRQPriority){
	// IPR -> 0xE000E400 Interrupt Priority Registers

	uint8_t IPR_idx = IRQNumber / 4; // select the correct IPR
	uint8_t IPR_offset = IRQNumber % 4; // get the offset for the above register selected
	uint8_t NoOfBitsNotApplicable = 4;
	*(NVIC_IPR + IPR_idx) |= ((IRQPriority << NoOfBitsNotApplicable) << (8 * IPR_offset));

}

void USART_IRQHandler(USART_HandleTypeDef_t *USART_handle){
	// In this function, check the TX or RX Interrupt and do the transfer
	// if Interrrupt Enable is set and Interrupt has occured
	if((USART_handle->USARTx->SR & USART_SR_TXE_MASK) && (USART_handle->USARTx->CR1 & USART_CR1_TXEIE_MASK)){
		// check the mode and send Data
		// add the data in DR and increment the len and pointer
		USART_handle->USARTx->DR = *((uint8_t *)USART_handle->TxBuffer);
		USART_handle->TxLen--;
		USART_handle->TxBuffer++;

		if(USART_handle->TxLen == 0){
			// once the len becomes 0, close the transmission
			USART_handle->USARTx->CR1 &= ~(USART_CR1_TXEIE_MASK);

			// reset the buffer and Len
			USART_handle->TxBuffer = NULL;
			USART_handle->TxLen = 0;
			USART_handle->TxState = USART_READY;

			//callback function, and pass Handle
		}

	}else if((USART_handle->USARTx->SR & USART_SR_RXNE_MASK) && (USART_handle->USARTx->CR1 & USART_CR1_RXNEIE_MASK)){
		// check the mode and Receive Data
		// 8 bit
		// add the data in DR and increment the len and pointer
		*((uint8_t *)USART_handle->RxBuffer) = USART_handle->USARTx->DR;
		USART_handle->RxLen--;
		USART_handle->RxBuffer++;


		if(USART_handle->RxLen == 0){
			// once the len becomes 0, close the transmission
			USART_handle->USARTx->CR2 &= ~(USART_CR1_RXNEIE_MASK);

			// reset the buffer and Len
			USART_handle->RxBuffer = NULL;
			USART_handle->RxLen = 0;
			USART_handle->RxState = USART_READY;

			//callback function, and pass Handle
		}
	}
}


void NVIC_USART_Enable(USART_RegTypeDef_t *USARTx){
	if(USARTx == USART1){
		USART_IRQ_ITConfig(IRQ_NO_USART1, ENABLE);
	}else if(USARTx == USART2){
		USART_IRQ_ITConfig(IRQ_NO_USART2, ENABLE);
	}else if(USARTx == USART3){
		USART_IRQ_ITConfig(IRQ_NO_USART3, ENABLE);
	}
}

void USART_SendData_IT(USART_HandleTypeDef_t *USART_Handle, uint8_t *TxBuffer, uint32_t len){
	// check the currentState
	if(USART_Handle->TxState != USART_BUSY_IN_TX){
		USART_RegTypeDef_t *USARTx = USART_Handle->USARTx;

		// Clear the buffers
		USART_Handle->TxBuffer = TxBuffer;
		USART_Handle->TxLen = len;

		// set the state
		USART_Handle->TxState = USART_BUSY_IN_TX;

		// configure local and global IT
		USARTx->CR2 |= (1 << USART_CR1_TXEIE);

		NVIC_USART_Enable(USARTx);
	}
}

void USART_ReceiveData_IT(USART_HandleTypeDef_t *USART_Handle, uint8_t *RxBuffer, uint32_t len){
	USART_RegTypeDef_t *USARTx = USART_Handle->USARTx;
	// check the currentState
	if(USART_Handle->RxState != USART_BUSY_IN_RX){

		// Clear the buffers
		USART_Handle->RxBuffer = RxBuffer;
		USART_Handle->RxLen = len;

		// set the state
		USART_Handle->RxState = USART_BUSY_IN_RX;

		// configure local and global IT
		USARTx->CR2 |= (1 << USART_CR1_RXNEIE);

		NVIC_USART_Enable(USARTx);
	}
}
