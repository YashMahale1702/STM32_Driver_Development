/*
 * 04_SPI_tx_testing.c
 *
 *  Created on: Mar 23, 2026
 *      Author: Yash
 */

/* SPI 2 pins
 *
 * MOSI 	- PB15
 * MISO 	- PB14
 * SCLK 	- PB13
 * NSS 		- PB12
 *
 * Alternate function AF5
 */

#include "stm32f446xx.h"


// Create the handles
SPI_HandleTypeDef_t SPI2_Handle;
GPIO_HandleTypeDef_t SPI2_Pin_Handle;

void delay(){
	for(int i = 0; i < 100000; i++);
}


void SPI2_GPIO_init(){
	// Configure GPIO for Alternate function
	SPI2_Pin_Handle.GPIOx = GPIOB;
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinMode = GPIO_MODE_ALTERNATE;
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinAltFuncMode = AFMODE_5;
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinOPType = GPIO_OPTYPE_PUSHPULL;
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	// MOSI
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_15;
	GPIO_Init(&SPI2_Pin_Handle);

	// MISO
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_14;
	GPIO_Init(&SPI2_Pin_Handle);

	// SCLK
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_13;
	GPIO_Init(&SPI2_Pin_Handle);

	// NSS
	SPI2_Pin_Handle.GPIO_Init.GPIO_PinNumber = GPIO_PIN_12;
	GPIO_Init(&SPI2_Pin_Handle);
}


void SPI2_Init(){
	// configure the SPI peripheral -> SPI2 in transmit only Mode
	// We can Disable SSM and MISO, Highest Speed so / 2 clk is used
	// with Mode 0, Phase & Polarity is 0
	SPI2_Handle.SPIx = SPI2;
	SPI2_Handle.SPI_Init.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2_Handle.SPI_Init.SPI_BusConfig = SPI_BUS_CONFIG_FULLDUPLEX;
	SPI2_Handle.SPI_Init.SPI_ClkSpeed = SPI_CLK_SPEED_DIV32;
	SPI2_Handle.SPI_Init.SPI_DataFrameFormat = SPI_DFF_8BIT;
	SPI2_Handle.SPI_Init.SPI_CPOL = SPI_CPOLARITY_0;
	SPI2_Handle.SPI_Init.SPI_CPHA = SPI_CPHASE_0;
	SPI2_Handle.SPI_Init.SPI_SSM = SPI_SSM_ENABLE;
	SPI2_Handle.SPI_Init.SPI_SSI = SPI_SSI_HIGH;

	SPI_Init(&SPI2_Handle);
}

int main(void){

	// Init the GPIO Pins in AF Mode for all 4 pins (SPI2)
	SPI2_GPIO_init();

	// Init SPI2 with the Configurations
	SPI2_Init();

	// SPI Init
	SPI_Init(&SPI2_Handle);

	// Pull clock low, sendData and pull it High again
	// SendData
	GPIO_WriteToOutputPin(SPI2_Pin_Handle.GPIOx, GPIO_PIN_12, GPIO_PIN_RESET);
	SPI_SendData(SPI2_Handle.SPIx, (uint8_t *)"Hello World", 11);
	GPIO_WriteToOutputPin(SPI2_Pin_Handle.GPIOx, GPIO_PIN_12, GPIO_PIN_SET);

	//
	delay();
	SPI_SendData(SPI2_Handle.SPIx, (uint8_t *)"This is Something", 17);

	// superloop
	while(1){
		//
	}

	return 0;
}
