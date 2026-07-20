#ifndef __IRC_H 
#define __IRC_H  

#include "sys.h" 
#include "delay.h"

extern u32 hw_jsm;	  // 定义一个32位数据变量，保存接收码
extern u8 hw_jsbz;  // 定义一个8位数据的变量，用于指示接收标志
extern u8 remote_val;

#define ir PAin(1);
void Drv_Hw_Init (void);
u8 Drv_Hw_RecordHightTime (void);
void Med_Hw_ReadKeyValue (void);
void EXTI15_10_IRQHandler(void);   // 红外遥控外部中断

#endif

