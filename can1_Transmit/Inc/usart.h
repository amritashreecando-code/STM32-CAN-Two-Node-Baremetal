/*
 * usart.h
 *
 *  Created on: Dec 26, 2025
 *      Author: DELL
 */

#ifndef USART_H_
#define USART_H_

#include <stdint.h>

#include "base.h"


#define USART1_BRR_OFFSET			(0x08)
#define USART1_BRR					(*(volatile uint32_t*)(USART1_PERIPHERAL + USART1_BRR_OFFSET))

#define USART1_CR1_OFFSET			(0x0C)
#define USART1_CR1					(*(volatile uint32_t*)(USART1_PERIPHERAL + USART1_CR1_OFFSET))

#define USART1_SR_OFFSET			(0x00)
#define USART1_SR					(*(volatile uint32_t*)(USART1_PERIPHERAL + USART1_SR_OFFSET))

#define USART1_DR_OFFSET			(0x04)
#define USART1_DR					(*(volatile uint32_t*)(USART1_PERIPHERAL + USART1_DR_OFFSET))

#define RCC_APB2ENR_OFFSET			(0x18)
#define RCC_APB2ENR					(*(volatile uint32_t*)(RCC_PERIPHERAL + RCC_APB2ENR_OFFSET))


/*enable bits*/
#define RCC_APB2ENR_USART1EN		(1U << 14)

/*function prototypes*/
void usart_init(void);
void usart_sendchar(char);
void usart_sendstring(const char*);
void usart_sendHex(uint8_t);
void usart_sendHex32(uint32_t);
void delay_ms(uint32_t);


#endif /* USART_H_ */
