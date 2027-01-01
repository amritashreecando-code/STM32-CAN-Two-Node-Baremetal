/*
 * can.h
 *
 *  Created on: Dec 26, 2025
 *      Author: DELL
 */

#ifndef CAN_H_
#define CAN_H_

#include "base.h"

#include <stdint.h>

// CAN Message Structure
typedef struct {
    uint32_t id;
    uint8_t len;
    uint8_t data[8];
} CAN_Message;

/*enable bits*/
/*#define CAN1_MCR_INRQ				(1U << 0)
#define CAN1_MSR_INAK				(1U << 0)
#define CAN1_FMR_FINIT				(1U << 0)
#define CAN1_FA1R_FACT0				(1U << 0)
#define CAN1_FS1R_FSC0				(1U << 0)
#define CAN1_FFA1R_FFA0				(1U << 0)
#define RCC_APB1ENR_CAN1EN			(1U << 25)*/

#define RCC_APB1ENR_OFFSET			(0x1C)
#define RCC_APB1ENR					(*(volatile uint32_t*)(RCC_PERIPHERAL + RCC_APB1ENR_OFFSET))

//CAN control and status registers
#define CAN1_BTR_OFFSET				(0x1C)
#define CAN1_BTR					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_BTR_OFFSET))

#define CAN1_MCR_OFFSET				(0x00)
#define CAN1_MCR					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_MCR_OFFSET))

#define CAN1_MSR_OFFSET				(0x04)
#define CAN1_MSR					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_MSR_OFFSET))

#define CAN1_TSR_OFFSET				(0x08)
#define CAN1_TSR					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_TSR_OFFSET))

#define CAN1_RF0R_OFFSET			(0x0C)
#define CAN1_RF0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_RF0R_OFFSET))

//CAN transmit registers
#define CAN1_TI0R_OFFSET			(0x180)
#define CAN1_TI0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_TI0R_OFFSET))

#define CAN1_TDT0R_OFFSET			(0x184)
#define CAN1_TDT0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_TDT0R_OFFSET))

#define CAN1_TDL0R_OFFSET			(0x188)
#define CAN1_TDL0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_TDL0R_OFFSET))

#define CAN1_TDH0R_OFFSET			(0x18C)
#define CAN1_TDH0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_TDH0R_OFFSET))

//CAN receive registers
#define CAN1_RI0R_OFFSET			(0x1B0)
#define CAN1_RI0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_RI0R_OFFSET))

#define CAN1_RDT0R_OFFSET			(0x1B4)
#define CAN1_RDT0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_RDT0R_OFFSET))

#define CAN1_RDL0R_OFFSET			(0x1B8)
#define CAN1_RDL0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_RDL0R_OFFSET))

#define CAN1_RDH0R_OFFSET			(0x1BC)
#define CAN1_RDH0R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_RDH0R_OFFSET))

//CAN filter registers
#define CAN1_FMR_OFFSET				(0x200)
#define CAN1_FMR					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_FMR_OFFSET))

#define CAN1_FA1R_OFFSET			(0x21C)
#define CAN1_FA1R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_FA1R_OFFSET))

#define CAN1_FM1R_OFFSET			(0x204)
#define CAN1_FM1R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_FM1R_OFFSET))

#define CAN1_F0R1_OFFSET			(0x240)
#define CAN1_F0R1					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_F0R1_OFFSET))

#define CAN1_F0R2_OFFSET			(0x244)
#define CAN1_F0R2					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_F0R2_OFFSET))

#define CAN1_FS1R_OFFSET			(0x20C)
#define CAN1_FS1R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_FS1R_OFFSET))

#define CAN1_FFA1R_OFFSET			(0x214)
#define CAN1_FFA1R					(*(volatile uint32_t*)(CAN1_PERIPHERAL + CAN1_FFA1R_OFFSET))




/*function prototypes*/
void can1_init();
uint8_t CAN1_Transmit(CAN_Message *msg);
//uint8_t CAN1_Receive(CAN_Message *msg);
void Display_CAN_TX(CAN_Message *msg);
/*function prototypes*/
void usart_init(void);
void usart_sendchar(char);
void usart_sendstring(const char*);
void usart_sendHex(uint8_t);
void usart_sendHex32(uint32_t);
void delay_ms(uint32_t);

//void Display_CAN_RX(CAN_Message *msg);


#endif /* CAN_H_ */
