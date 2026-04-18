/*
 * stm32f446xx_spi.h
 *
 *  Created on: Mar 22, 2026
 *      Author: Yash
 */

#ifndef INC_STM32F446XX_SPI_H_
#define INC_STM32F446XX_SPI_H_

#include<stdint.h>
#include "stm32f446xx.h"

/*************************************************** Structures ****************************************************/
/*configuration struct for user application*/
typedef struct{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_ClkSpeed;
	uint8_t SPI_DataFrameFormat;
	uint8_t SPI_CPOL; // idle edge is polarity
	uint8_t SPI_CPHA; // this is for the edge
	uint8_t SPI_SSM;  // Software Slave management (if there is only 1 slave)
	uint8_t SPI_SSI;
}SPI_InitTypeDef_t;


typedef struct{
	SPI_RegTypeDef_t *SPIx;
	SPI_InitTypeDef_t SPI_Init;

	// For IT Mode
	uint8_t *TxBuffer;
	uint8_t *RxBuffer;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxState;
	uint8_t RxState;

	// DMA-specific state variables
	uint8_t *pDMATxBuffer;
	uint8_t *pDMARxBuffer;
	uint32_t DMATxLen;
	uint32_t DMARxLen;
}SPI_HandleTypeDef_t;


/********************************************** SPI specific Macros ****************************************************/

#define SPI_DEVICE_MODE_SLAVE				(0U)
#define SPI_DEVICE_MODE_MASTER				(1U)

#define SPI_BUS_CONFIG_FULLDUPLEX			(1U)
#define SPI_BUS_CONFIG_HALFDUPLEX			(2U)
#define SPI_BUS_CONFIG_SIMPLEX_RX			(3U)

#define SPI_CLK_SPEED_DIV2					(0U)
#define SPI_CLK_SPEED_DIV4					(1U)
#define SPI_CLK_SPEED_DIV8					(2U)
#define SPI_CLK_SPEED_DIV16					(3U)
#define SPI_CLK_SPEED_DIV32					(4U)
#define SPI_CLK_SPEED_DIV64					(5U)
#define SPI_CLK_SPEED_DIV128				(6U)
#define SPI_CLK_SPEED_DIV256				(7U)

#define SPI_DFF_8BIT						(0U)
#define SPI_DFF_16BIT						(1U)

#define SPI_SSM_DISABLE						(0U)
#define SPI_SSM_ENABLE						(1U)

#define SPI_SSI_LOW							(0U)
#define SPI_SSI_HIGH						(1U)

#define SPI_CPHASE_0						(0U)
#define SPI_CPHASE_1						(1U)

#define SPI_CPOLARITY_0						(0U)
#define SPI_CPOLARITY_1						(1U)


// Status register mask
#define SPI_SR_TXE_MASK						(1 << SPI_SR_TXE)
#define SPI_SR_RXNE_MASK					(1 << SPI_SR_RXNE)
#define SPI_SR_BSY_MASK						(1 << SPI_SR_BSY)

// Interrupt Enable Mask
#define SPI_CR2_TXEIE_MASK					(1 << SPI_CR2_TXEIE)
#define SPI_CR2_RXNEIE_MASK					(1 << SPI_CR2_RXNEIE)


// States IT Mode
#define SPI_READY							(0U)
#define SPI_BUSY_IN_TX						(1U)
#define SPI_BUSY_IN_RX						(2U)



/*
 ********************************************* ALL APIs supported by SPI Driver *******************************************
*/


/*
 clock control to the peripheral
*/
void SPI_PeriClockControl(SPI_RegTypeDef_t *SPIx, uint8_t EnOrDi);


/*
 Init and De-Init
*/

void SPI_Init(SPI_HandleTypeDef_t *SPI_Handle);
void SPI_DeInit(SPI_RegTypeDef_t *SPIx);


/*
read and write operations
*/
void SPI_SendData(SPI_RegTypeDef_t *SPIx, uint8_t *TxBuffer, uint32_t len);
void SPI_ReceiveData(SPI_RegTypeDef_t *SPIx, uint8_t *RxBuffer, uint32_t len);


/*
 *  IRQ config and handler
*/
void SPI_IRQ_ITConfig(uint8_t IRQNumber, uint8_t EnOrDi);
void SPI_IRQ_PrioConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandler(SPI_HandleTypeDef_t *SPI_handle);
void NVIC_SPI_Enable(SPI_RegTypeDef_t *SPIx);

uint8_t SPI_SendData_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *RxBuffer, uint32_t len);
uint8_t SPI_ReceiveData_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *RxBuffer, uint32_t len);


// DMA-related function prototypes
void SPI_DMA_Init(SPI_HandleTypeDef_t *SPI_Handle);
void SPI_DMA_Transmit(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint32_t Len);
void SPI_DMA_Receive(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData, uint32_t Len);

// Helper Functions
__attribute__((weak)) void SPI_Interrupt_Callback(SPI_HandleTypeDef_t *SPI_Handle);
void Configure_SSI(SPI_RegTypeDef_t *SPIx, uint8_t EnorDI);


#endif /* INC_STM32F446XX_SPI_H_ */
