/*
 * usart.c
 *
 *  Created on: Dec 26, 2025
 *      Author: DELL
 */

#include "usart.h"

/*enable bits*/
#define RCC_APB2ENR_USART1EN		(1U << 14)
#define USART1_SR_TXE				(1U << 7)


void usart_init(void)
{
	//Enable clk access to USART1EN
	RCC_APB2ENR |= RCC_APB2ENR_USART1EN;

	//configure USART: 9600 baud rate @ 8MHZ( default HSI freq)
	//BRR consists of 4 (0,1,2,3) FRACTION bits and 12 (bits 4 to 15) of the MANTISSA

	//Step 1: Calculate USART_DIV
	//USART_DIV = USART_CLK/(16 * baud_rate) = 8MHZ/(16 * 9600) = 52.0833

	//step 2: Extract the fractional part ie 0.0833 and multiply it by 16 OR find out which
	//multiple of 1/16 is closest to 0.0833
	// 0/16 = too small, 1/16 = 0.0625(close), 2/16 = 0.125(too big)

	//Therefore the value to store in the fraction bits is 1 . So mantissa = 52, fraction = 1
	//so BRR = (52 << 4) | 1 = 0000 0011 0100 0001 = 0x341

	//Or simply BRR = USART_CLK /baud rate = 8MHZ / 9600 = 833 = 0x341

	USART1_BRR = 0x341;

	//Enable the transmitter,receiver and the USART peripheral in USART1_CR1 reg
	USART1_CR1 |= (1<<3) | (1<<2) | (1 << 13);

}
// for sending 1 byte from board to PC in USART communication
void usart_sendchar(char ch)
{
	while(!(USART1_SR & USART1_SR_TXE)); //wait for TXE to be set
	USART1_DR = ch;

}
//for sending a string
void usart_sendstring(const char *str)
{
	while(*str)
	{
		usart_sendchar(*str++);
	}
}
//for sending 8 bit data like DLC,data low byte and data high byte
void usart_sendHex(uint8_t value)
{
	const char hex[] = "0123456789ABCDEF";
	usart_sendchar(hex[value >> 4]);
	usart_sendchar(hex[value & 0x0F]);
}
//for sending 32 bit data ie the msg ID,eg = 0x123 which is received here as a 32 bit value 0x00000123
void usart_sendHex32(uint32_t value)
{
	usart_sendstring("0x");
	for(int i = 3; i>= 0; i--)
	{
		usart_sendHex((value >> (i * 8)) & 0xFF);
	}
}
void delay_ms(uint32_t ms)
{
	for(uint32_t i = 0;i < ms * 2000;i++)
	{
	}
}

