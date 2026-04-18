/*
 * stm32f446xx.h
 *
 *  Created on: Mar 1, 2026
 *      Author: Yash
 */

#ifndef INC_STM32F446XX_H_
#define INC_STM32F446XX_H_

#include<stdint.h>
#include<stddef.h>
#define __IO volatile

/************************************************* Processor Specific ***********************************************/
/*
 * 	NVIC Registers
 */

#define NVIC_ISER_BASEADDR		0xE000E100U
#define NVIC_ICER_BASEADDR		0XE000E180U
#define NVIC_IPR_BASEADDR		0xE000E400U

#define NVIC_ISER				((volatile uint32_t *)NVIC_ISER_BASEADDR)
#define NVIC_ICER				((volatile uint32_t *)NVIC_ICER_BASEADDR)
#define NVIC_IPR				((volatile uint32_t *)NVIC_IPR_BASEADDR)


/*********************************** Definition of Address (Memory, Bus, Peripheral) ************************************/
/* Memory Address*/
#define FLASH_BASEADDR  		0x08000000UL
#define SRAM1_BASEADDR  		0x20000000UL
#define SRAM2_BASEADDR  		0x2001C000UL
#define SRAM_BASEADDR   		SRAM1_BASEADDR
#define ROM_BASEADDR    		0x1FFF0000UL


 /*AHBx & APBx Bus Address*/
#define PERIPH_BASEADDR      	0x40000000UL
#define APB1PERIPH_BASEADDR  	PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR  	0x40010000UL
#define AHB1PERIPH_BASEADDR  	0x40020000UL
#define AHB2PERIPH_BASEADDR 	0x50000000UL

/* Peripherals on APB1 bus*/
#define SPI2_BASEADDR 			(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR 			(APB1PERIPH_BASEADDR + 0x3C00)

#define I2C1_BASEADDR 			(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR 			(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR 			(APB1PERIPH_BASEADDR + 0x5C00)

#define USART2_BASEADDR			(APB1PERIPH_BASEADDR + 0x4400)
#define USART3_BASEADDR			(APB1PERIPH_BASEADDR + 0x4800)
#define UART4_BASEADDR			(APB1PERIPH_BASEADDR + 0x4C00)
#define UART5_BASEADDR			(APB1PERIPH_BASEADDR + 0x5000)


/* Peripherals on APB2 bus*/
#define USART1_BASEADDR			(APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR			(APB2PERIPH_BASEADDR + 0x1400)

#define SPI1_BASEADDR 			(APB2PERIPH_BASEADDR + 0x3000)
#define SPI4_BASEADDR 			(APB2PERIPH_BASEADDR + 0x3400)

#define SYSCFG_BASEADDR			(APB2PERIPH_BASEADDR + 0x3800)
#define EXTI_BASEADDR			(APB2PERIPH_BASEADDR + 0x3C00)

/* Peripherals on AHB1 bus*/
#define GPIOA_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR			(AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR			(AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOF_BASEADDR			(AHB1PERIPH_BASEADDR + 0x1400)
#define GPIOG_BASEADDR			(AHB1PERIPH_BASEADDR + 0x1800)
#define GPIOH_BASEADDR			(AHB1PERIPH_BASEADDR + 0x1C00)

#define RCC_BASEADDR			(AHB1PERIPH_BASEADDR + 0x3800)

/* Peripherals on AHB2 bus*/


 /******************************************** Register definition structures ******************************************/

/* GPIO RegDef */
typedef struct{
	__IO uint32_t MODER;    /*!< GPIO port mode register,               Address offset: 0x00      */
	__IO uint32_t OTYPER;   /*!< GPIO port output type register,        Address offset: 0x04      */
	__IO uint32_t OSPEEDR;  /*!< GPIO port output speed register,       Address offset: 0x08      */
	__IO uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register,  Address offset: 0x0C      */
	__IO uint32_t IDR;      /*!< GPIO port input data register,         Address offset: 0x10      */
	__IO uint32_t ODR;      /*!< GPIO port output data register,        Address offset: 0x14      */
	__IO uint32_t BSRR;     /*!< GPIO port bit set/reset register,      Address offset: 0x18      */
	__IO uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C      */
	__IO uint32_t AFR[2];   /*!< GPIO alternate function High & low     Address offset: 0x20-0x24 */
}GPIO_RegTypeDef_t;


/* RCC RegDef*/
typedef struct{
	__IO uint32_t CR;            /*!< RCC clock control register,                                  Address offset: 0x00 */
	__IO uint32_t PLLCFGR;       /*!< RCC PLL configuration register,                              Address offset: 0x04 */
	__IO uint32_t CFGR;          /*!< RCC clock configuration register,                            Address offset: 0x08 */
	__IO uint32_t CIR;           /*!< RCC clock interrupt register,                                Address offset: 0x0C */
	__IO uint32_t AHB1RSTR;      /*!< RCC AHB1 peripheral reset register,                          Address offset: 0x10 */
	__IO uint32_t AHB2RSTR;      /*!< RCC AHB2 peripheral reset register,                          Address offset: 0x14 */
	__IO uint32_t AHB3RSTR;      /*!< RCC AHB3 peripheral reset register,                          Address offset: 0x18 */
	uint32_t      RESERVED0;     /*!< Reserved, 0x1C                                                                    */
	__IO uint32_t APB1RSTR;      /*!< RCC APB1 peripheral reset register,                          Address offset: 0x20 */
	__IO uint32_t APB2RSTR;      /*!< RCC APB2 peripheral reset register,                          Address offset: 0x24 */
	uint32_t      RESERVED1[2];  /*!< Reserved, 0x28-0x2C                                                               */
	__IO uint32_t AHB1ENR;       /*!< RCC AHB1 peripheral clock register,                          Address offset: 0x30 */
	__IO uint32_t AHB2ENR;       /*!< RCC AHB2 peripheral clock register,                          Address offset: 0x34 */
	__IO uint32_t AHB3ENR;       /*!< RCC AHB3 peripheral clock register,                          Address offset: 0x38 */
	uint32_t      RESERVED2;     /*!< Reserved, 0x3C                                                                    */
	__IO uint32_t APB1ENR;       /*!< RCC APB1 peripheral clock enable register,                   Address offset: 0x40 */
	__IO uint32_t APB2ENR;       /*!< RCC APB2 peripheral clock enable register,                   Address offset: 0x44 */
	uint32_t      RESERVED3[2];  /*!< Reserved, 0x48-0x4C                                                               */
	__IO uint32_t AHB1LPENR;     /*!< RCC AHB1 peripheral clock enable in low power mode register, Address offset: 0x50 */
	__IO uint32_t AHB2LPENR;     /*!< RCC AHB2 peripheral clock enable in low power mode register, Address offset: 0x54 */
	__IO uint32_t AHB3LPENR;     /*!< RCC AHB3 peripheral clock enable in low power mode register, Address offset: 0x58 */
	uint32_t      RESERVED4;     /*!< Reserved, 0x5C                                                                    */
	__IO uint32_t APB1LPENR;     /*!< RCC APB1 peripheral clock enable in low power mode register, Address offset: 0x60 */
	__IO uint32_t APB2LPENR;     /*!< RCC APB2 peripheral clock enable in low power mode register, Address offset: 0x64 */
	uint32_t      RESERVED5[2];  /*!< Reserved, 0x68-0x6C                                                               */
	__IO uint32_t BDCR;          /*!< RCC Backup domain control register,                          Address offset: 0x70 */
	__IO uint32_t CSR;           /*!< RCC clock control & status register,                         Address offset: 0x74 */
	uint32_t      RESERVED6[2];  /*!< Reserved, 0x78-0x7C                                                               */
	__IO uint32_t SSCGR;         /*!< RCC spread spectrum clock generation register,               Address offset: 0x80 */
	__IO uint32_t PLLI2SCFGR;    /*!< RCC PLLI2S configuration register,                           Address offset: 0x84 */
	__IO uint32_t PLLSAICFGR;    /*!< RCC PLLSAI configuration register,                           Address offset: 0x88 */
	__IO uint32_t DCKCFGR;       /*!< RCC Dedicated Clocks configuration register,                 Address offset: 0x8C */
	__IO uint32_t CKGATENR;      /*!< RCC Clocks Gated ENable Register,                            Address offset: 0x90 */
	__IO uint32_t DCKCFGR2;      /*!< RCC Dedicated Clocks configuration register 2,               Address offset: 0x94 */
}RCC_RegTypeDef_t;


/*EXTI RegDef Struct*/
typedef struct{
	__IO uint32_t IMR;    /*!< EXTI Interrupt mask register,            Address offset: 0x00 */
	__IO uint32_t EMR;    /*!< EXTI Event mask register,                Address offset: 0x04 */
	__IO uint32_t RTSR;   /*!< EXTI Rising trigger selection register,  Address offset: 0x08 */
	__IO uint32_t FTSR;   /*!< EXTI Falling trigger selection register, Address offset: 0x0C */
	__IO uint32_t SWIER;  /*!< EXTI Software interrupt event register,  Address offset: 0x10 */
	__IO uint32_t PR;     /*!< EXTI Pending register,                   Address offset: 0x14 */
}EXTI_RegTypeDef_t;


/*SYSCFG RegDef Struct*/
typedef struct
{
  __IO uint32_t MEMRMP;       /*!< SYSCFG memory remap register,                      Address offset: 0x00      */
  __IO uint32_t PMC;          /*!< SYSCFG peripheral mode configuration register,     Address offset: 0x04      */
  __IO uint32_t EXTICR[4];    /*!< SYSCFG external interrupt configuration registers, Address offset: 0x08-0x14 */
  uint32_t      RESERVED[2];  /*!< Reserved, 0x18-0x1C                                                          */
  __IO uint32_t CMPCR;        /*!< SYSCFG Compensation cell control register,         Address offset: 0x20      */
  uint32_t      RESERVED1[2]; /*!< Reserved, 0x24-0x28                                                          */
  __IO uint32_t CFGR;         /*!< SYSCFG Configuration register,                     Address offset: 0x2C      */
} SYSCFG_RegTypeDef;


/*SPI RegDef Struct*/
typedef struct
{
  __IO uint32_t CR1;        /*!< SPI control register 1 (not used in I2S mode),      Address offset: 0x00 */
  __IO uint32_t CR2;        /*!< SPI control register 2,                             Address offset: 0x04 */
  __IO uint32_t SR;         /*!< SPI status register,                                Address offset: 0x08 */
  __IO uint32_t DR;         /*!< SPI data register,                                  Address offset: 0x0C */
  __IO uint32_t CRCPR;      /*!< SPI CRC polynomial register (not used in I2S mode), Address offset: 0x10 */
  __IO uint32_t RXCRCR;     /*!< SPI RX CRC register (not used in I2S mode),         Address offset: 0x14 */
  __IO uint32_t TXCRCR;     /*!< SPI TX CRC register (not used in I2S mode),         Address offset: 0x18 */
  __IO uint32_t I2SCFGR;    /*!< SPI_I2S configuration register,                     Address offset: 0x1C */
  __IO uint32_t I2SPR;      /*!< SPI_I2S prescaler register,                         Address offset: 0x20 */
} SPI_RegTypeDef_t;


/**
  * @brief Universal Synchronous Asynchronous Receiver Transmitter
  */

typedef struct
{
  __IO uint32_t SR;         /*!< USART Status register,                   Address offset: 0x00 */
  __IO uint32_t DR;         /*!< USART Data register,                     Address offset: 0x04 */
  __IO uint32_t BRR;        /*!< USART Baud rate register,                Address offset: 0x08 */
  __IO uint32_t CR1;        /*!< USART Control register 1,                Address offset: 0x0C */
  __IO uint32_t CR2;        /*!< USART Control register 2,                Address offset: 0x10 */
  __IO uint32_t CR3;        /*!< USART Control register 3,                Address offset: 0x14 */
  __IO uint32_t GTPR;       /*!< USART Guard time and prescaler register, Address offset: 0x18 */
} USART_RegTypeDef_t;


 /*********************************************  Peripheral definitions *********************************************/
#define GPIOA 					((GPIO_RegTypeDef_t *)GPIOA_BASEADDR)
#define GPIOB 					((GPIO_RegTypeDef_t *)GPIOB_BASEADDR)
#define GPIOC 					((GPIO_RegTypeDef_t *)GPIOC_BASEADDR)
#define GPIOD 					((GPIO_RegTypeDef_t *)GPIOD_BASEADDR)
#define GPIOE 					((GPIO_RegTypeDef_t *)GPIOE_BASEADDR)
#define GPIOF 					((GPIO_RegTypeDef_t *)GPIOF_BASEADDR)
#define GPIOG 					((GPIO_RegTypeDef_t *)GPIOG_BASEADDR)
#define GPIOH 					((GPIO_RegTypeDef_t *)GPIOH_BASEADDR)

#define RCC						((RCC_RegTypeDef_t *)RCC_BASEADDR)

#define EXTI					((EXTI_RegTypeDef_t *)EXTI_BASEADDR)

#define SYSCFG					((SYSCFG_RegTypeDef *)SYSCFG_BASEADDR)

#define SPI1					((SPI_RegTypeDef_t *)SPI1_BASEADDR)
#define SPI2					((SPI_RegTypeDef_t *)SPI2_BASEADDR)
#define SPI3					((SPI_RegTypeDef_t *)SPI3_BASEADDR)

#define USART1					((USART_RegTypeDef_t *)USART1_BASEADDR)
#define USART2					((USART_RegTypeDef_t *)USART2_BASEADDR)
#define USART3					((USART_RegTypeDef_t *)USART3_BASEADDR)
#define UART4					((USART_RegTypeDef_t *)UART4_BASEADDR)
#define UART5					((USART_RegTypeDef_t *)UART5_BASEADDR)
#define USART6					((USART_RegTypeDef_t *)USART6_BASEADDR)
/************************************************* Clock Enable macros *********************************************/

/* For GPIOx*/
#define GPIOAEN_PIN				(0U)
#define GPIOA_PCLK_EN()			(RCC->AHB1ENR |= (0x1 << GPIOAEN_PIN))
#define GPIOBEN_PIN				(1U)
#define GPIOB_PCLK_EN()			(RCC->AHB1ENR |= (0x1 << GPIOBEN_PIN))
#define GPIOCEN_PIN				(2U)
#define GPIOC_PCLK_EN()			(RCC->AHB1ENR |= (0x1 << GPIOCEN_PIN))
#define GPIODEN_PIN				(3U)
#define GPIOD_PCLK_EN()			(RCC->AHB1ENR |= (0x1 << GPIODEN_PIN))

/* For I2C : I2C1, I2C2 & I2C3*/
#define I2C1EN_PIN				(21U)
#define I2C1EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << I2C1EN_PIN))
#define I2C2EN_PIN				(22U)
#define I2C2EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << I2C2EN_PIN))
#define I2C3EN_PIN				(23U)
#define I2C3EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << I2C3EN_PIN))

/* For SPI : SPI1, SPI2 & SPI3*/
#define SPI1EN_PIN				(12U)
#define SPI1EN_PCLK_EN()		(RCC->APB2ENR |= (0x1 << SPI1EN_PIN))
#define SPI2EN_PIN				(14U)
#define SPI2EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << SPI2EN_PIN))
#define SPI3EN_PIN				(15U)
#define SPI3EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << SPI3EN_PIN))

/* For USART & UART : USART2, UART3, UART4, UART5*/
#define USART1EN_PIN			(4U)
#define USART1EN_PCLK_EN()		(RCC->APB2ENR |= (0x1 << USART1EN_PIN))
#define USART2EN_PIN			(17U)
#define USART2EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << USART2EN_PIN))
#define USART3EN_PIN			(18U)
#define USART3EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << USART3EN_PIN))
#define UART4EN_PIN				(19U)
#define UART4EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << UART4EN_PIN))
#define UART5EN_PIN				(20U)
#define UART5EN_PCLK_EN()		(RCC->APB1ENR |= (0x1 << UART5EN_PIN))
#define USART6EN_PIN			(5U)
#define USART6EN_PCLK_EN()		(RCC->APB2ENR |= (0x1 << USART6EN_PIN))

/* For SYSCFG Peripheral */
#define SYSCFGEN_PIN			(14U)
#define SYSCFG_PCLK_EN()		(RCC->APB2ENR |= (0x1 << SYSCFGEN_PIN))



/****************************************** Reset Peripheral ****************************************************/

/*Reset Macros using RCC (reset & clock control) peripheral*/

/* GPIO Reset */
#define GPIOARST_PIN			(0U)
#define GPIOA_RESET()			do{(RCC->AHB1RSTR |= (0x1 << GPIOARST_PIN)); (RCC->AHB1RSTR &= ~(0x1 << GPIOARST_PIN));}while(0)
#define GPIOBRST_PIN			(1U)
#define GPIOB_RESET()			do{(RCC->AHB1RSTR |= (0x1 << GPIOBRST_PIN)); (RCC->AHB1RSTR &= ~(0x1 << GPIOBRST_PIN));}while(0)
#define GPIOCRST_PIN			(2U)
#define GPIOC_RESET()			do{(RCC->AHB1RSTR |= (0x1 << GPIOCRST_PIN)); (RCC->AHB1RSTR &= ~(0x1 << GPIOCRST_PIN));}while(0)
#define GPIODRST_PIN			(3U)
#define GPIOD_RESET()			do{(RCC->AHB1RSTR |= (0x1 << GPIODRST_PIN)); (RCC->AHB1RSTR &= ~(0x1 << GPIODRST_PIN));}while(0)

/* SPI Reset */
#define SPI1RST_PIN				(12U)
#define SPI1_RESET()			do{(RCC->APB2RSTR |= (0x1 << SPI1RST_PIN)); (RCC->APB2RSTR &= ~(0x1 << SPI1RST_PIN));}while(0)
#define SPI2RST_PIN				(14U)
#define SPI2_RESET()			do{(RCC->APB1RSTR |= (0x1 << SPI2RST_PIN)); (RCC->APB1RSTR &= ~(0x1 << SPI2RST_PIN));}while(0)
#define SPI3RST_PIN				(15U)
#define SPI3_RESET()			do{(RCC->APB1RSTR |= (0x1 << SPI3RST_PIN)); (RCC->APB1RSTR &= ~(0x1 << SPI3RST_PIN));}while(0)

#define USART1RST_PIN			(4U)
#define USART1_RESET()			do{(RCC->APB2RSTR |= (0x1 << USART1RST_PIN)); (RCC->APB2RSTR &= ~(0x1 << USART1RST_PIN));}while(0)
#define USART2RST_PIN			(17U)
#define USART2_RESET()			do{(RCC->APB1RSTR |= (0x1 << USART2RST_PIN)); (RCC->APB1RSTR &= ~(0x1 << USART2RST_PIN));}while(0)
#define USART3RST_PIN			(18U)
#define USART3_RESET()			do{(RCC->APB1RSTR |= (0x1 << USART3RST_PIN)); (RCC->APB1RSTR &= ~(0x1 << USART3RST_PIN));}while(0)
#define UART4RST_PIN			(19U)
#define UART4_RESET()			do{(RCC->APB1RSTR |= (0x1 << UART4RST_PIN)); (RCC->APB1RSTR &= ~(0x1 << UART4RST_PIN));}while(0)
#define UART5RST_PIN			(20U)
#define UART5_RESET()			do{(RCC->APB1RSTR |= (0x1 << UART5RST_PIN)); (RCC->APB1RSTR &= ~(0x1 << UART5RST_PIN));}while(0)
#define USART6RST_PIN			(5U)
#define USART6_RESET()			do{(RCC->APB2RSTR |= (0x1 << USART6RST_PIN)); (RCC->APB2RSTR &= ~(0x1 << USART6RST_PIN));}while(0)

/****************************************** Generic Macros ****************************************************/
#define SET						(1U)
#define RESET					(0U)
#define GPIO_PIN_SET			SET
#define GPIO_PIN_RESET			RESET
#define ENABLE 					(1U)
#define DISABLE					(0U)


/****************************************** Bit Position macros of SPI  ****************************************************/
// CR1 Register
#define SPI_CR1_ENABLE						(6U)
#define SPI_CR1_MSTR						(2U)
#define SPI_CR1_BRR							(3U)
#define SPI_CR1_DFF							(11U)
#define SPI_CR1_CPOL						(1U)
#define SPI_CR1_CPHA						(0U)
#define SPI_CR1_SSM							(9U)
#define SPI_CR1_SSI							(8U)
#define SPI_CR1_BIDIMODE					(15U)
#define SPI_CR1_BIDIOE						(14U)
#define SPI_CR1_RONLY						(10U)

#define SPI_CR2_TXEIE						(7U)
#define SPI_CR2_RXNEIE						(6U)

// Status Register
#define SPI_SR_RXNE							(0U)
#define SPI_SR_TXE							(1U)
#define SPI_SR_BSY							(7U)

/****************************************** Bit Position macros of USART ****************************************************/
#define USART_CR1_ENABLE					(13U)
#define USART_CR1_RE						(2U)
#define USART_CR1_TE						(3U)
#define USART_CR1_PARITY					(10U)
#define USART_CR1_PARITY_SELECTION			(9U)
#define USART_CR1_WORDLENGTH				(12U)
#define USART_CR2_STOP_BITS					(13U)
#define USART_CR3_HALFDUPLEX				(3U)
#define USART_CR3_RTS						(8U)
#define USART_CR3_CTS						(9U)

#define USART_CR1_TXEIE						(7U)
#define USART_CR1_TCIE						(6U)
#define USART_CR1_RXNEIE					(5U)

#define USART_CR3_DMAT						(7U)
#define USART_CR3_DMAR						(6U)

// Status Register
#define USART_SR_TXE						(7U)
#define USART_SR_RXNE						(5U)
#define USART_SR_TC							(6U)
#define USART_SR_PARITY						(0U)
#define USART_SR_FRAMING					(1U)
#define USART_SR_NOISE						(2U)
#define USART_SR_OVR						(3U)

// Baud rate
#define USART_BRR_FRACTION					(0U)
#define USART_BRR_FRACTION_WIDTH			(4U)
#define USART_BRR_MANTISA					(4U)
#define USART_BRR_MANTISA_WIDTH				(12U)
/******************************************* IRQ Numbers for NVIC (using vector Table) ******************************/

#define IRQ_NO_EXTI0			(6U)
#define IRQ_NO_EXTI1			(7U)
#define IRQ_NO_EXTI2			(8U)
#define IRQ_NO_EXTI3			(9U)
#define IRQ_NO_EXTI4			(10U)
#define IRQ_NO_EXTI5_9			(23U)
#define IRQ_NO_EXTI10_15		(40U)

#define IRQ_NO_SPI1				(35U)
#define IRQ_NO_SPI2				(36U)
#define IRQ_NO_SPI3				(51U)

#define IRQ_NO_USART1			(44U)
#define IRQ_NO_USART2			(45U)
#define IRQ_NO_USART3			(46U)

// Include other peripheral Drivers header
#include "stm32f446xx_spi.h"
#include "stm32f446xx_gpio.h"
#include <stm32f446xx_usart.h>

#endif /* INC_STM32F446XX_H_ */
