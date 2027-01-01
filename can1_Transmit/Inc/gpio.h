/*
 * gpio.h
 *
 *  Created on: Dec 26, 2025
 *      Author: DELL
 */

#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>

#include "base.h"

/*enable bits*/
#define RCC_GPIOAEN					(1U << 2)
#define RCC_GPIOBEN					(1U << 3)
#define RCC_AFIOEN					(1U << 0)


#define GPIOA_CRH_OFFSET			(0x04)
#define GPIOA_CRH					(*(volatile uint32_t*)(GPIOA_PERIPHERAL + GPIOA_CRH_OFFSET))

#define GPIOB_CRH_OFFSET			(0x04)
#define GPIOB_CRH					(*(volatile uint32_t*)(GPIOB_PERIPHERAL + GPIOB_CRH_OFFSET))

#define RCC_APB2ENR_OFFSET			(0x18)
#define RCC_APB2ENR					(*(volatile uint32_t*)(RCC_PERIPHERAL + RCC_APB2ENR_OFFSET))

#define AFIO_MAPR_OFFSET			(0x04)
#define AFIO_MAPR					(*(volatile uint32_t*)(AFIO_PERIPHERAL + AFIO_MAPR_OFFSET))

/*function prototypes*/
void gpio_init(void);

#endif /* GPIO_H_ */
