/*
 * stm32f446xx_spi.c
 *
 *  Created on: Mar 22, 2026
 *      Author: Yash
 */
#include "stm32f446xx.h"

/*
 *  Peripheral Clock
*/

void SPI_PeriClockControl(SPI_RegTypeDef_t *SPIx, uint8_t EnOrDi) {
  // if Enable
  if (EnOrDi == ENABLE) {
    // Enable the clock for the given GPIO port
    if (SPIx == SPI1) {
      SPI1EN_PCLK_EN();
    } else if (SPIx == SPI2) {
      SPI2EN_PCLK_EN();
    } else if (SPIx == SPI3) {
      SPI3EN_PCLK_EN();
    }
  } else {
    // Disable the clock, using similar macros but using CLEAR bit
  }
}

/*
 *  Init Function
*/

void SPI_Init(SPI_HandleTypeDef_t *SPI_Handle) {

  // Get the Init and the SPIx
  SPI_RegTypeDef_t *SPIx = SPI_Handle->SPIx;
  SPI_InitTypeDef_t *SPI_Init = &SPI_Handle->SPI_Init;

  // Enable the Peripheral Clock
  SPI_PeriClockControl(SPIx, ENABLE);

  // Configure the Mode (Master or slave)
  SPIx->CR1 &= ~(1 << SPI_CR1_MSTR);
  SPIx->CR1 |= (SPI_Init->SPI_DeviceMode << SPI_CR1_MSTR);

  // Configure the Bus, FD, HD or simplex
  if (SPI_Init->SPI_BusConfig == SPI_BUS_CONFIG_FULLDUPLEX) {
    // BiDi mode should be cleared -> 2 Line unidirectional is selected
    SPIx->CR1 &= ~(1 << SPI_CR1_BIDIMODE);

  } else if (SPI_Init->SPI_BusConfig == SPI_BUS_CONFIG_HALFDUPLEX) {
    // BiDi mode should be Enabled -> BiDirectional Mode is selected
    SPIx->CR1 |= (1 << SPI_CR1_BIDIMODE);

    // also enable the transmit Mode
    SPIx->CR1 |= (1 << SPI_CR1_BIDIOE);

  } else if (SPI_Init->SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RX) {
    // Enable the RONLY bit and disable BiDi Mode
    SPIx->CR1 &= ~(1 << SPI_CR1_BIDIMODE);
    SPIx->CR1 |= (1 << SPI_CR1_RONLY);
  }

  // configure the clock speed (3 bits)
  SPIx->CR1 &= ~(7 << SPI_CR1_BRR);
  SPIx->CR1 |= (SPI_Init->SPI_ClkSpeed << SPI_CR1_BRR);

  // configure the Data frame format
  SPIx->CR1 &= ~(1 << SPI_CR1_DFF);
  SPIx->CR1 |= (SPI_Init->SPI_DataFrameFormat << SPI_CR1_DFF);

  // configure the Software Slave management
  SPIx->CR1 &= ~(1 << SPI_CR1_SSM);
  SPIx->CR1 |= (SPI_Init->SPI_SSM << SPI_CR1_SSM);

  // Configure Polariy and phase
  SPIx->CR1 &= ~(1 << SPI_CR1_CPOL);
  SPIx->CR1 |= (SPI_Init->SPI_CPOL << SPI_CR1_CPOL);

  SPIx->CR1 &= ~(1 << SPI_CR1_CPHA);
  SPIx->CR1 |= (SPI_Init->SPI_CPHA << SPI_CR1_CPHA);

  // Configure SSI if SSM is Enabled
  if (SPI_Init->SPI_SSM == SPI_SSM_ENABLE) {
    SPIx->CR1 |= (SPI_Init->SPI_SSI << SPI_CR1_SSI);
  }

  // IMP -> Enable the peripheral after the configuration
  SPIx->CR1 |= (1 << SPI_CR1_ENABLE);
}

/*
 *  DeInit Function
*/

void SPI_DeInit(SPI_RegTypeDef_t *SPIx) {
  if (SPIx == SPI1) {
    SPI1_RESET();
  } else if (SPIx == SPI2) {
    SPI2_RESET();
  } else if (SPIx == SPI3) {
    SPI3_RESET();
  }
}

/*
 *  SendData
*/

void SPI_SendData(SPI_RegTypeDef_t *SPIx, uint8_t *TxBuffer, uint32_t len) {

  // until len is 0, Transmit the data to the TxBuffer
  // (which will be moved to Shift Reg. for the Transfer)
  while (len > 0) {

    // For Each Byte of Data to sent; check Flag not set and stay in the loop
    // until flag is set
    while (!(SPIx->SR & SPI_SR_TXE_MASK)) {
      // do some timeout (optional)
    }

    // check the mode and send Data
    if (((SPIx->CR1 >> SPI_CR1_DFF) & 0x1) == 0) {
      // 8 bit
      // add the data in DR and increment the len and pointer
      SPIx->DR = *((uint8_t *)TxBuffer);
      len -= 1;
      TxBuffer++;
    } else {
      // 16 bit data
      SPIx->DR = *((uint16_t *)TxBuffer);
      len -= 2;
      (uint16_t *)TxBuffer++;
    }
  }

  /* Completion phase */
  // Wait until TX buffer is empty as well as Shift Register is empty
  // Which indicates that the Data has been successfully Transmitted
  while (!(SPIx->SR & SPI_SR_TXE_MASK))
    ;
  while (SPIx->SR & SPI_SR_BSY_MASK)
    ;
}

/*
 *  Receive Data
*/

void SPI_ReceiveData(SPI_RegTypeDef_t *SPIx, uint8_t *RxBuffer, uint32_t len) {

  // receive the data until Len is 0
  while (len > 0) {

    // For Each Byte of Data to Receive; check Flag not set and stay in the loop
    // until flag is set
    while (!(SPIx->SR & SPI_SR_RXNE_MASK)) {
      // do some timeout (optional)
    }

    // if the RX Buffer is NE then Data is present
    // check the mode and send Data
    if (((SPIx->CR1 >> SPI_CR1_DFF) & 0x1) == 0) {
      // 8 bit
      // add the data in DR and increment the len and pointer
      *((uint8_t *)RxBuffer) = SPIx->DR;
      len -= 1;
      RxBuffer++;
    } else {
      // 16 bit data
      *((uint16_t *)RxBuffer) = SPIx->DR;
      len -= 2;
      (uint16_t *)RxBuffer++;
    }
  }

  /* Completion phase */
  // Wait until BSY flag is set to 0
  // Which indicates that the Data has been successfully Received
  while (SPIx->SR & SPI_SR_BSY_MASK)
    ;
}

/*
 * IRQ config and handler
 */

void SPI_IRQ_ITConfig(uint8_t IRQNumber, uint8_t EnOrDi) {

  // Enable or Disable the NVIC & set the Priority
  // NVIC_ISER0 : Interrupt Set-enable Registers
  // NVIC_ICER0 : Interrupt Clear-enable Registers

  uint8_t Reg_idx = IRQNumber / 32;
  uint8_t Reg_offset = IRQNumber % 32;

  // For Enable
  if (EnOrDi == ENABLE) {
    *(NVIC_ISER + Reg_idx) |= (0x1 << (Reg_offset));
  } else {
    *(NVIC_ICER + Reg_idx) |= (0x1 << (Reg_offset));
  }
}

void SPI_IRQ_PrioConfig(uint8_t IRQNumber, uint8_t IRQPriority) {
  // IPR -> 0xE000E400 Interrupt Priority Registers

  uint8_t IPR_idx = IRQNumber / 4; // select the correct IPR
  uint8_t IPR_offset =
      IRQNumber % 4; // get the offset for the above register selected
  uint8_t NoOfBitsNotApplicable = 4;
  *(NVIC_IPR + IPR_idx) |=
      ((IRQPriority << NoOfBitsNotApplicable) << (8 * IPR_offset));
}

void NVIC_SPI_Enable(SPI_RegTypeDef_t *SPIx) {
  if (SPIx == SPI1) {
    SPI_IRQ_ITConfig(IRQ_NO_SPI1, ENABLE);
  } else if (SPIx == SPI2) {
    SPI_IRQ_ITConfig(IRQ_NO_SPI2, ENABLE);
  } else if (SPIx == SPI3) {
    SPI_IRQ_ITConfig(IRQ_NO_SPI3, ENABLE);
  }
}

uint8_t SPI_SendData_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *TxBuffer,
                        uint32_t len) {

  uint8_t currentState = SPI_Handle->TxState;
  if (currentState != SPI_BUSY_IN_TX) {
    // Store the TXBuffer and Len
    SPI_Handle->TxBuffer = TxBuffer;
    SPI_Handle->TxLen = len;

    // mark the state as BUSY so that no other communication happens
    SPI_Handle->TxState = SPI_BUSY_IN_TX;

    // Enable the TXEIE, Local interrupt
    SPI_Handle->SPIx->CR2 |= (SPI_CR2_TXEIE_MASK);

    // Enable Global IT; NVIC
    NVIC_SPI_Enable(SPI_Handle->SPIx);
  }

  return currentState;
}

uint8_t SPI_ReceiveData_IT(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *RxBuffer,
                           uint32_t len) {

  uint8_t currentState = SPI_Handle->RxState;
  if (currentState != SPI_BUSY_IN_RX) {
    // Store the RXBuffer and Len
    SPI_Handle->RxBuffer = RxBuffer;
    SPI_Handle->RxLen = len;

    // mark the state as BUSY so that no other communication happens
    SPI_Handle->TxState = SPI_BUSY_IN_RX;

    // Enable the TXEIE, Local interrupt
    SPI_Handle->SPIx->CR2 |= (SPI_CR2_RXNEIE_MASK);

    // Enable Global IT; NVIC
    NVIC_SPI_Enable(SPI_Handle->SPIx);
  }

  return currentState;
}

void SPI_IRQHandler(SPI_HandleTypeDef_t *SPI_Handle) {

  // check if Interrupt is triggered due to TXE
  // check if TXE is set and the TXEIE bit was enabled for TX Interrupt
  if ((SPI_Handle->SPIx->SR & SPI_SR_TXE_MASK) &&
      (SPI_Handle->SPIx->CR2 & SPI_CR2_TXEIE_MASK)) {
    // check the mode and send Data
    if (((SPI_Handle->SPIx->CR1 >> SPI_CR1_DFF) & 0x1) == 0) {
      // 8 bit
      // add the data in DR and increment the len and pointer
      SPI_Handle->SPIx->DR = *((uint8_t *)SPI_Handle->TxBuffer);
      SPI_Handle->TxLen -= 1;
      SPI_Handle->TxBuffer++;
    } else {
      // 16 bit data
      SPI_Handle->SPIx->DR = *((uint16_t *)SPI_Handle->TxBuffer);
      SPI_Handle->TxLen -= 2;
      (uint16_t *)SPI_Handle->TxBuffer++;
    }

    if (SPI_Handle->TxLen == 0) {
      // once the len becomes 0, close the transmission
      SPI_Handle->SPIx->CR2 &= ~(SPI_CR2_TXEIE_MASK);

      // reset the buffer and Len
      SPI_Handle->TxBuffer = NULL;
      SPI_Handle->TxLen = 0;
      SPI_Handle->TxState = SPI_READY;

      // callback function, and pass Handle
      SPI_Interrupt_Callback(SPI_Handle);
    }

  } else if ((SPI_Handle->SPIx->SR & SPI_SR_RXNE_MASK) &&
             (SPI_Handle->SPIx->CR2 & SPI_CR2_RXNEIE_MASK)) {
    // check the mode and Receive Data
    if (((SPI_Handle->SPIx->CR1 >> SPI_CR1_DFF) & 0x1) == 0) {
      // 8 bit
      // add the data in DR and increment the len and pointer
      *((uint8_t *)SPI_Handle->RxBuffer) = SPI_Handle->SPIx->DR;
      SPI_Handle->RxLen -= 1;
      SPI_Handle->RxBuffer++;
    } else {
      // 16 bit data
      *((uint16_t *)SPI_Handle->RxBuffer) = SPI_Handle->SPIx->DR;
      SPI_Handle->RxLen -= 2;
      (uint16_t *)SPI_Handle->RxBuffer++;
    }

    if (SPI_Handle->RxLen == 0) {
      // once the len becomes 0, close the transmission
      SPI_Handle->SPIx->CR2 &= ~(SPI_CR2_RXNEIE_MASK);

      // reset the buffer and Len
      SPI_Handle->RxBuffer = NULL;
      SPI_Handle->RxLen = 0;
      SPI_Handle->RxState = SPI_READY;

      // callback function, and pass Handle
      SPI_Interrupt_Callback(SPI_Handle);
    }
  }
}
/*
 *
 *  Helper Functions
*/
void Configure_SSI(SPI_RegTypeDef_t *SPIx, uint8_t EnorDI) {
  if (EnorDI == ENABLE) {
    SPIx->CR1 |= (1 << SPI_CR1_SSI);
  } else {
    SPIx->CR1 &= ~(1 << SPI_CR1_SSI);
  }
}

//void SPI_DMA_Init(SPI_HandleTypeDef_t *SPI_Handle) {
//  // Enable the DMA clock (example for DMA1)
//  RCC->AHB1ENR |= (1 << 21); // DMA1 clock enable
//
//  // Configure the DMA stream for SPI TX (example for DMA1_Stream4)
//  DMA1_Stream4->CR = 0; // Reset the control register
//  DMA1_Stream4->PAR = (uint32_t)&SPI_Handle->SPIx->DR;     // Peripheral address
//  DMA1_Stream4->M0AR = (uint32_t)SPI_Handle->pDMATxBuffer; // Memory address
//  DMA1_Stream4->NDTR = SPI_Handle->DMATxLen; // Number of data items
//
//  // Configure the DMA stream for SPI RX (example for DMA1_Stream3)
//  DMA1_Stream3->CR = 0; // Reset the control register
//  DMA1_Stream3->PAR = (uint32_t)&SPI_Handle->SPIx->DR;     // Peripheral address
//  DMA1_Stream3->M0AR = (uint32_t)SPI_Handle->pDMARxBuffer; // Memory address
//  DMA1_Stream3->NDTR = SPI_Handle->DMARxLen; // Number of data items
//
//  // Configure DMA stream control registers (example settings)
//  DMA1_Stream4->CR |= (1 << 6);  // Memory increment mode
//  DMA1_Stream4->CR |= (1 << 8);  // Peripheral-to-memory direction
//  DMA1_Stream4->CR |= (1 << 16); // High priority
//
//  DMA1_Stream3->CR |= (1 << 6);  // Memory increment mode
//  DMA1_Stream3->CR |= (0 << 8);  // Memory-to-peripheral direction
//  DMA1_Stream3->CR |= (1 << 16); // High priority
//}
//
//void SPI_DMA_Transmit(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData,
//                      uint32_t Len) {
//  // Configure DMA for transmission
//  SPI_Handle->pDMATxBuffer = pData;
//  SPI_Handle->DMATxLen = Len;
//
//  DMA1_Stream4->M0AR = (uint32_t)pData; // Update memory address
//  DMA1_Stream4->NDTR = Len;             // Update number of data items
//
//  // Enable DMA stream
//  DMA1_Stream4->CR |= (1 << 0); // Enable stream
//
//  // Enable SPI TX DMA request
//  SPI_Handle->SPIx->CR2 |= (1 << SPI_CR2_TXDMAEN);
//}
//
//void SPI_DMA_Receive(SPI_HandleTypeDef_t *SPI_Handle, uint8_t *pData,
//                     uint32_t Len) {
//  // Configure DMA for reception
//  SPI_Handle->pDMARxBuffer = pData;
//  SPI_Handle->DMARxLen = Len;
//
//  DMA1_Stream3->M0AR = (uint32_t)pData; // Update memory address
//  DMA1_Stream3->NDTR = Len;             // Update number of data items
//
//  // Enable DMA stream
//  DMA1_Stream3->CR |= (1 << 0); // Enable stream
//
//  // Enable SPI RX DMA request
//  SPI_Handle->SPIx->CR2 |= (1 << SPI_CR2_RXDMAEN);
//}
//
//// DMA interrupt handlers (example for DMA1_Stream4 and DMA1_Stream3)
//void DMA1_Stream4_IRQHandler(void) {
//  // Check for transfer complete interrupt
//  if (DMA1->HISR & (1 << 5)) {
//    // Clear the interrupt flag
//    DMA1->HIFCR |= (1 << 5);
//
//    // Disable the DMA stream
//    DMA1_Stream4->CR &= ~(1 << 0);
//
//    // Notify application (callback or flag)
//  }
//}
//
//void DMA1_Stream3_IRQHandler(void) {
//  // Check for transfer complete interrupt
//  if (DMA1->LISR & (1 << 5)) {
//    // Clear the interrupt flag
//    DMA1->LIFCR |= (1 << 5);
//
//    // Disable the DMA stream
//    DMA1_Stream3->CR &= ~(1 << 0);
//
//    // Notify application (callback or flag)
//  }
//}
