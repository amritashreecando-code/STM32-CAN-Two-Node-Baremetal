/*
 * gpio.c
 *
 *  Created on: Dec 26, 2025
 *      Author: DELL
 */

#include "gpio.h"

/*enable bits*/
#define RCC_GPIOAEN					(1U << 2)
#define RCC_GPIOBEN					(1U << 3)
#define AFIOEN						(1U << 0)

void gpio_init(void)
{
	//Allow clk access to GPIOA as we would choose PA9 and PA10 as USART_TX and USART_RX resp
	RCC_APB2ENR |= RCC_GPIOAEN;

	//allow clk access to GPIOB as we would choose PB8 and PB9 as CAN_RX and CAN_TX resp
	RCC_APB2ENR |= RCC_GPIOBEN;

	//Enable clk access to the alternate function I/O as both USART and CAN are alternate funcs
	RCC_APB2ENR |= RCC_AFIOEN;

	//configure pins PA9 and  PA10 for alternate functions as USART TX and RX
	//configure PA9(TX) as AF push pull
	GPIOA_CRH &= ~(0xF << 4); //Ist clear the 4 bits
	GPIOA_CRH |= (0xB << 4); //alternate func push pull
	// here MODE[1:0] = 11,output mode ,max speed = 50 MHZ and CNF[1:0] = 10 ,alternate func push pull

	//configure PA10(RX) as input floating
	GPIOA_CRH &= ~(0xF << 8);
	GPIOA_CRH |=(0x4 << 8);//floating input
	//here MODE[1:0] = 00,input mode and CNF[1;0] = 01, floating input

	//configure pins PB8 and PB9 as  altenate func RX and TX for CAN1 peripheral
	//configure PB9 (TX) as AF push pull
	GPIOB_CRH &= ~(0xF << 4);
	GPIOB_CRH |= (0xB << 4); //alternate func push pull
	//same as PA9(TX) for USART

	//configure PB8(RX) as input with pull up
	GPIOB_CRH &= ~(0xF << 0);
	GPIOB_CRH |= (0x8 << 0); //input with pull up
	//here MODE[1:0] = 00, input mode and CNF[1:0] = 10,input with pull up

	//Remap CAN to PB8 and PB9
	AFIO_MAPR |= (2 << 13);
}
