/*header.h*/
#include<lpc21xx.h>

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;



extern void uart0_init(u32);
extern void uart0_tx(u8);
extern u8 uart0_rx(void);
extern void uart0_intr_config(void);
extern void uart0_tx_string(char*);
extern void uart0_rx_string(u8*,s32);
extern void eint0_config(void);
extern void eint1_config(void);
extern void eint2_config(void);
