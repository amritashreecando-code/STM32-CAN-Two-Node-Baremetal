/*
 * can.c
 *
 *  Created on: Jun 8, 2026
 *      Author: DELL
 */


#include "can.h"
#include "usart.h"

/*enable bits*/
#define CAN1_MCR_INRQ				(1U << 0)
#define CAN1_MCR_SLEEP				(1U << 1)
#define CAN1_MCR_RQCP0				(1U << 0)
#define CAN1_MSR_INAK				(1U << 0)
#define CAN1_MSR_SLAK				(1U << 1)
#define CAN1_FMR_FINIT				(1U << 0)
#define CAN1_FM1R_FBM0  			(1U << 0)
#define CAN1_FA1R_FACT0				(1U << 0)
#define CAN1_FS1R_FSC0				(1U << 0)
#define CAN1_FFA1R_FFA0				(1U << 0)
#define CAN1_TI0R_TXRQ				(1U << 0)
#define CAN1_TSR_TME0				(1U << 26)
#define CAN1_TSR_TME1				(1U << 27)
#define CAN1_TSR_TME2				(1U << 28)
#define CAN1_TSR_RQCP0				(1U << 0)
#define CAN1_TSR_TKOK				(1U << 1)
#define CAN1_TSR_ALST0				(1U << 2)
#define CAN1_TSR_TERR				(1U << 3)
//#define CAN1_RF0R_FMP0				(3U << 0)
#define CAN1_RF0R_RFOM0				(1U << 5)
#define CAN1_RF0R_FULL0				(1U << 3)
#define CAN1_RF0R_FOVR0				(1U << 4)
#define RCC_APB1ENR_CAN1EN			(1U << 25)



/*function prototypes*/
void can1_init()
{
	RCC_APB1ENR |= RCC_APB1ENR_CAN1EN; //enable the CAN1 peripheral

	//clear sleep first as the can peripheral is in default sleep mode
	CAN1_MCR &= ~(CAN1_MCR_SLEEP);//SLEEP = 0

	//wait for hardware acknowledgement
	while(CAN1_MSR & (CAN1_MSR_SLAK));//SLAK = 0

	//Enter the CAN initialisation mode
	CAN1_MCR |= CAN1_MCR_INRQ;//INRQ = 1

	//wait for hardware to confirm that CAN1 peripheral is in initialisation mode by setting INAK bit
	while(!(CAN1_MSR & CAN1_MSR_INAK));//INAK = 1

	//Configure the BTR (500 kbps @ 8MHZ)
	//BTR consists of BRP(bits 0-9),10-15-RES,TS1(bits 16-19),TS2(bits 20-22),bit 23- reserved,SJW(bits24,25)

	//step1 : time interval of each clk tick  = 1/(8 * 10 ^ 6)= 125ns
	//bit time = 1/(125 * 10^3) = 8000ns

	//step2 : calculate the no of clk ticks per bit
	// 8000ns/125ns = 64 clk ticks per bit

	//step3: Split the clk ticks per bit into two factors ie 64 = 4 * 16 or (BRP+1)*tq
	// BRP + 1 = 4 or BRP = 3 ie the reg value of BRP is 3 (actual val - 1)


	//another way of calculating the BRP ie BRP = input freq/(no of time quanta) * CAN speed
	//here no  of time quanta = 16 and CAN speed = 500kbps and input freq = 8MHz
	// BRP = (8 * 10^6)/(16 * 500*10^3) = 1,so reg value = 0

	//step4: cal ts1. let the sample point be at 87.5%,so 87.5/100 = (SYNC+TS1)/(SYNC+TS1+TS2)
	//Here SYNC+TS1+TS2 = 16tq,so TS1 = 12tq and reg value is 11  & TS2 = 3tq so reg value = 2,
	//SJW <= min(TS1,TS2), SJW = 2tq so the actual value is 1
	//SJW<= (12,1) so SJW = 1

	CAN1_BTR = (0 << 0) | (11 << 16) | (2 << 20) | (1 << 24);

	//now configure filter regs
	//Filter initialisation for configuring the filter
	CAN1_FMR |= CAN1_FMR_FINIT;

	//set the mode for filter bank0
	CAN1_FM1R &= ~(CAN1_FM1R_FBM0);//mask mode,FBM0 = 0

	//Set the scale for filter bank 0
	CAN1_FS1R |= CAN1_FS1R_FSC0;// 32 bit scale,FSC0 = 1


	CAN1_F0R1 = 0x00000000; // accept all IDs ✓
	CAN1_F0R2 = 0x00000000; // mask nothing ✓

	//here we are not choosing an id pattern or mask bits as in the main.c file we have chosen id to
	//be 0x123 and no mask pattern ,so the filter accepts all ids

	//Activate filter 0
	CAN1_FA1R |= (CAN1_FA1R_FACT0); //FACT0 = 1

	//Set the FIFO0 after filtering the msg
	CAN1_FFA1R &= ~CAN1_FFA1R_FFA0; // FIFO0,FFA0 = 0

	//Exit filter initialisation
	CAN1_FMR &= ~CAN1_FMR_FINIT;

	//exit the initialisation of the can peripheral
	CAN1_MCR &= ~(CAN1_MCR_INRQ);//INRQ = 0

	//wait for hardware acknowledgement
	while(CAN1_MSR & CAN1_MSR_INAK);//INAK = 0


}

/*uint8_t CAN1_Transmit(CAN_Message *msg)
{
	uint8_t mailbox = 0xFF;// invalid mailbox no
	if(CAN1_TSR & CAN1_TSR_TME0) mailbox = 0;
	else if(CAN1_TSR & CAN1_TSR_TME1) mailbox = 1;
	else if(CAN1_TSR & CAN1_TSR_TME2) mailbox = 2;
	else return 0xFF;//all full

	if(mailbox == 0)
	{
		CAN1_TI0R = 0;//clear
		CAN1_TDT0R = msg->len;//store DLC written in main.c
		CAN1_TDL0R = (uint32_t)msg->data[3] << 24 | (uint32_t)msg->data[2] << 16 | (uint32_t)msg->data[1] << 8 | (uint32_t)msg->data[0];
		CAN1_TDH0R = (uint32_t)msg->data[7] << 24 | (uint32_t)msg->data[6] << 16 | (uint32_t)msg->data[5] << 8 | (uint32_t)msg->data[4];
		CAN1_TI0R = (msg->id << 21);
		CAN1_TI0R |= CAN1_TI0R_TXRQ;//TXRQ = 1

		//Here the hardware sets the RQCP0 bit for mailbox 0 as the request for transmission have been completed
		//we wait for hardware acknowledgement ie wait for RQCP0 = 1
		while(!(CAN1_TSR & CAN1_TSR_RQCP0));

		//now check for success or failure of the transmission
		if(CAN1_TSR & CAN1_TSR_TKOK)
		{
			//transmission successful
			//clear the RQCP0 bit by writing 1 to it
			CAN1_TSR |= (CAN1_TSR_RQCP0);
			return 1;//success
		}
		else //transmission failure
		{
			//transmission failure due to arbitration loss
			if(CAN1_TSR & CAN1_TSR_ALST0)
			{
				//clear RQCP0
				CAN1_TSR |= CAN1_TSR_RQCP0;
				return 0; //failure
			}
			if(CAN1_TSR & CAN1_TSR_TERR)//transmission failure due to bus error
			{
				//clear RQCP0
				CAN1_TSR |= CAN1_TSR_RQCP0;
				return 0;//failure
			}
		}
	}
	return 0;// if mailbox = 1 or 2,then return 0;


	}*/







uint8_t CAN1_Receive(CAN_Message *msg)
{
//check if messages are there in the mailbox 0
	if(!(CAN1_RF0R & 0x03)) return 0; //no messages to read

	//if there are messages in mailbox 0 ,read them

	//read messages
	msg->id = (CAN1_RI0R >> 21) & 0x7FF;
	msg->len = (CAN1_RDT0R & 0x0F);
	msg->data[0] = CAN1_RDL0R & 0xFF;
	msg->data[1] = ((CAN1_RDL0R >> 8) & 0xFF);
	msg->data[2] = ((CAN1_RDL0R >> 16) & 0xFF);
	msg->data[3] = ((CAN1_RDL0R >> 24) & 0xFF);
	msg->data[4] = CAN1_RDH0R & 0xFF;
	msg->data[5] = ((CAN1_RDH0R >> 8) & 0xFF);
	msg->data[6] = ((CAN1_RDH0R >> 16) & 0xFF);
	msg->data[7] = ((CAN1_RDH0R >> 24) & 0xFF);

	//Release FIFO0 mailbox 0;set by software
	CAN1_RF0R |= CAN1_RF0R_RFOM0;

	//hardware releases the front mailbox and clears the RFOM0
	//check the hardware for RFOM0= 0
	while(CAN1_RF0R & CAN1_RF0R_RFOM0);

	//now check the bits FUL0 and FOVR0
	//hardware sets the FULL0 bit if all the 3 FIFO mailboxes are full
	if(CAN1_RF0R & CAN1_RF0R_FULL0)
	{
		CAN1_RF0R |= CAN1_RF0R_FULL0;
	}

	//now if FULL0 = 1 and a new message arrives, then FOVR0 is set by hardware,message is lost
	if(CAN1_RF0R & CAN1_RF0R_FOVR0)
	{
		CAN1_RF0R |= CAN1_RF0R_FOVR0;
	}

	return 1; //always return 1 ie successful if messages are read
}

/*void Display_CAN_TX(CAN_Message *msg)
{
	usart_sendstring("\r\n[TX] ID:");
	usart_sendHex32(msg->id);
	usart_sendstring("len: ");
	usart_sendHex(msg->len);
	usart_sendstring("data: ");
	for(int i = 0;i<msg->len;i++)
	{
		usart_sendHex(msg->data[i]);
		usart_sendchar(' ');

	}
}*/

void Display_CAN_RX(CAN_Message *msg)
{
	usart_sendstring("\r\n[RX] ID:");
	usart_sendHex32(msg->id);
	usart_sendstring("len: ");
	usart_sendHex(msg->len);
	usart_sendstring("data: ");
	for(int i = 0;i<msg->len;i++)
	{
		usart_sendHex(msg->data[i]);
		usart_sendchar(' ');

	}
}

