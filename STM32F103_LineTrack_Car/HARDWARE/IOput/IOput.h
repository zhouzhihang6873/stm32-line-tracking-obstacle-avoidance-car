#ifndef __IOPUT_H 
#define __IOPUT_H  

#include "sys.h" 
#include "delay.h"
#include "lcd.h"

#define key1 PBin(7)
#define key2 PBin(6)
#define key3 PBin(5)
#define BEEP PCout(13)
#define JDQ PAout(0)


extern u8 set_flag,add_flag,dec_flag;


void output_init(void);
void input_init(void);
void key_scan(u8 key1_up,u8 key2_up,u8 key3_up);
#endif

