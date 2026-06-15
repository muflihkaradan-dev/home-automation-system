/*eint0.c*/
#include<lpc21xx.h>
#include"header.h"

extern u8 sw1Flag,sw2Flag,sw3Flag;
void EINT0_Handler(void)__irq{
	EXTINT=1;//eint0 interrupt flag cleared
	sw1Flag=1;
	VICVectAddr=0;
}
void EINT1_Handler(void)__irq{
	EXTINT=2;//eint0 interrupt flag cleared
	sw2Flag=1;
	VICVectAddr=0;
}
void EINT2_Handler(void)__irq{
	EXTINT=4;//eint0 interrupt flag cleared
	sw3Flag=1;
	VICVectAddr=0;
}
void eint0_config(){
	/*eint0 init*/
	PINSEL1|=0x1;//p0.16-->eint0
	EXTMODE|=1;//eint0 edge triggered
	EXTPOLAR=0;//eint0 falling edge triggered
	
	/*VIC init*/
	VICIntSelect &= ~(1<<14);
	VICVectCntl0= 14|(1<<5);
	VICVectAddr0= (u32)EINT0_Handler;
	VICIntEnable = (1<<14);
}
void eint1_config(){	
	/*eint1 init*/
	PINSEL0|=0x20000000;//p0.14-->eint1
	EXTMODE|=(1<<1);//eint1 edge triggered
	EXTPOLAR=0;//eint1 falling edge triggered
	
	/*VIC init*/
	VICIntSelect &= ~(1<<15);
	VICVectCntl1= 15|(1<<5);
	VICVectAddr1= (u32)EINT1_Handler;
	VICIntEnable = (1<<15);
}
void eint2_config(){	
	/*eint2 init*/
	PINSEL0|=0x80000000;//p0.15-->eint2
	EXTMODE|=(1<<2);//eint2 edge triggered
	EXTPOLAR=0;//eint2 falling edge triggered
	
	/*VIC init*/
	VICIntSelect &= ~(1<<16);
	VICVectCntl3= 16|(1<<5);
	VICVectAddr3= (u32)EINT2_Handler;
	VICIntEnable = (1<<16);
}




