/*uart0_driver.c*/

#include<lpc21xx.h>
#include"header.h"
extern u8 rxbuf,rxFlag;
void uart0_init(u32 baud){
	s32 a[]={15,60,30};
	s32 pclk,divisor; 
	pclk=a[VPBDIV]*1000000;
	divisor=pclk/(16*baud);
	PINSEL0|=0x5;//p0.0->TXD0 p0.1->RXD0
	U0LCR=0x83;
	U0DLL=divisor&0xFF;
	U0DLM=(divisor>>8)&0xFF;
	U0LCR=0x03;
}
void UART0_Handler()__irq{
	u8 value=U0IIR&0xE;
	if(value==4){//receive interrupt
		rxbuf=U0RBR;
		uart0_tx(rxbuf);
		uart0_tx_string("\r\n");
		rxFlag=1;
	}
	VICVectAddr=0;
}
void uart0_intr_config(){
	/*UART0 intr init*/
	U0IER=1;
	
	/*VIC init*/
	VICIntSelect&= ~(1<<6);//UART0 as IRQ Interrupt
	VICVectCntl2=(1<<5)|6;
	VICVectAddr2=(u32)UART0_Handler;
	VICIntEnable=(1<<6);
}
#define THRE (U0LSR>>5&1)
void uart0_tx(u8 data){
	U0THR=data;
	while(THRE==0);
}
#define RDR (U0LSR&1)
u8 uart0_rx(void){
	while(RDR==0);
	return U0RBR;
}
void uart0_tx_string(char *ptr){
	while(*ptr){
		uart0_tx(*ptr);
		ptr++;
	}
}
void uart0_rx_string(u8 *p,s32 len){
	s32 i;
	for(i=0;i<len;i++){
		p[i]=uart0_rx();
		if(p[i]=='\r')
			break;
	}
	p[i]='\0';
}
