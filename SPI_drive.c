#include "stm32f10x.h"
#include "gp_drive.h"
#include "systick.h"
#include "SPI_drive.h"


// pins for SPI1 
/*
A4 - SPI1-SS
A5 - SPI1-SCK
A6 - SPI1-MISO
A7 - SPI1-MOSI
*/

//pins for SPI2
/*
B12 - SPI1-SS
B13 - SPI1-SCK
B14 - SPI1-MISO
B15 - SPI1-MOSI
*/

//intialisation function of SPI
void spi_init(unsigned short spi)
{
	if (spi == 1)
	{
		//Activate the SPI peripheral and also alternate AFIO function
		RCC->APB2ENR |= 0x1000;
		RCC->APB2ENR |= 1;
		//set up the pin
		init_GP(PA,4,OUT50,O_GP_PP);
		init_GP(PA,5,OUT50,O_AF_PP);
		init_GP(PA,6,IN,I_PP);
		init_GP(PA,7,OUT50,O_AF_PP);
		//******Setting up the SPI peripheral****
		SPI1->CR1 |= 0x4; // Setting up the master mode
		SPI1->CR1 |= 0x31; // fclk/256 clock selection for slave 
		// before enabling SPI we need to enable its output
		SPI1->CR2 |= 0x4; // enabling the output
		SPI1->CR1 |= 0x40; //Enabling SPI peripheral
		W_GP(PA,4,1);
	}
	else if (spi == 2)
	{
		// Activating SPI2
		RCC->APB1ENR |= 0x4000;
		//setting up pins
		init_GP(PB,12,OUT50,O_GP_PP);
		init_GP(PB,13,OUT50,O_AF_PP);
		init_GP(PB,14,IN,I_PP);
		init_GP(PB,15,OUT50,O_AF_PP);
		//setting up SPI peripheral
		SPI2->CR1 |= 0x4; // Setting up the master mode
		SPI2->CR1 |= 0x31; // fclk/256 clock selection for slave 
		// before enabling SPI we need to enable its output
		SPI2->CR2 |= 0x4; // enabling the output
		SPI2->CR1 |= 0x40; //Enabling SPI peripheral
		W_GP(PB,12,1);
	}
}

//spi function to send one char
void spi_tx(unsigned short spi,char a)
{
	if (spi == 1)
	{
		W_GP(PA,4,0); 
		SPI1->DR = a;
		while(SPI1->SR & 0x80){}
		W_GP(PA,4,1);
		
	}
	else if(spi == 2)
	{
		W_GP(PB,12,0);
		SPI2->DR = a;
		while(SPI2->SR & 0x80){}
		W_GP(PB,12,1);
		
	}
		
}

void spi_msg(unsigned short spi,char str[])
{
	int i = 0;
	if (spi == 1)
	{
		W_GP(PA,4,0);
		while (str[i]) // sending till string is not empty 
		{
			
			SPI1->DR = str[i];
			while(SPI1->SR & 0x80){}
			
			i++;
		}
		W_GP(PA,4,1);
	}
	else if (spi == 2)
	{
		W_GP(PA,12,0);
		while (str[i])
		{
			SPI2->DR = str[i];
			while(SPI2->SR & 0x80){}
			i++;
		}
		W_GP(PB,12,1);
	}
}
		