/*main.c*/
#include"header.h"

u8 sw1Flag,sw2Flag,sw3Flag,rxFlag,rxbuf;
//sw1Flag->Bulb Manual Switch
//sw2Flag->Fan Manual Switch
//sw3Flag->Mode Changing Switch
#define Bulb (1<<17)
#define Fan (1<<18)
#define Mode (1<<19)

#define STATE ((IOPIN0>>20)&1)
int main(){

	int Bflag=0,Fflag=0,Mflag=0,tempFlag=0,tempFlag2=0,previousState=0;
	IODIR0=Bulb|Fan|Mode;
	IOSET0=Mode;
	
	uart0_init(9600);
	eint0_config();//connected sw1
	eint1_config();//connected sw2
	eint2_config();//connected sw3
	uart0_intr_config();
	uart0_tx_string("Initialization...\r\n");
	while(1){
		if(STATE&&(previousState==0))//If Bluetooth connected->STATE pin=1 
			uart0_tx_string("Bluetooth connected\r\n");
		if(!Mflag){
			if(sw2Flag||sw1Flag){
				sw1Flag=sw2Flag=0;
			}
			tempFlag2=0;
			if(!tempFlag||(STATE&&(previousState==0))){
				uart0_tx_string("'a':Bulb ON\r\n'b':Bulb OFF\r\n'c':Fan ON\r\n'd':Fan OFF\r\n\r\n");
				tempFlag=1;
			}
			IOSET0=Mode;
			if(rxFlag){
				rxFlag=0;
				tempFlag=0;
				switch(rxbuf){
					case 'a':IOSET0=Bulb;Bflag=1;break;
					case 'b':IOCLR0=Bulb;Bflag=0;break;
					case 'c':IOSET0=Fan;Fflag=1;break;
					case 'd':IOCLR0=Fan;Fflag=0;break;
					default:uart0_tx_string("Unknown input\r\n");
				}
			}
		}
		else{
			if(rxFlag)
				rxFlag=0;
			tempFlag=0;
			if((!tempFlag2)||(STATE&&(previousState==0))){
				uart0_tx_string("In Manual Mode,Bluetooth mode disabled\r\n");
				tempFlag2=1;
			}
			IOCLR0=Mode;
			if(sw1Flag){
				Bflag ^= 1;
				if(Bflag)
					IOSET0=Bulb;
				else
					IOCLR0=Bulb;
				sw1Flag=0;
			}
			if(sw2Flag){
				Fflag ^= 1;
				if(Fflag)
					IOSET0=Fan;
				else
					IOCLR0=Fan;
				sw2Flag=0;
			}
		}
		if(sw3Flag){
			sw3Flag=0;
			Mflag^=1;
		}
			previousState=STATE;
	}
}
