#include "IOput.h"
u8 set_flag,add_flag,dec_flag;
/**************************星一工作室***************************
声明：本程序只供学习使用，未经作者许可，不得用于其它任何用途
型号：STM32F103C8T6
公众号：星一电子工作室			   
B站教程号：星一工作室
***************************星一工作室***************************/ 	  

void output_init()//????I/O??????
{
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12|GPIO_Pin_0; //PC.10  DATA
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOA, &GPIO_InitStructure);//???GPIOA.10
	GPIO_SetBits(GPIOA,GPIO_Pin_12|GPIO_Pin_0);
	
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_AFIO, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13; //PC.10  DATA
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOC, &GPIO_InitStructure);//???GPIOA.10
	GPIO_SetBits(GPIOC,GPIO_Pin_13);
}
void input_init()
{
	GPIO_InitTypeDef GPIO_InitStructure;
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15; //PC.10 DATA
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;
//	GPIO_Init(GPIOB, &GPIO_InitStructure);//???GPIOA.10
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7; //PC.10 DATA
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_Init(GPIOB, &GPIO_InitStructure);//???GPIOA.10
}
//    ɨ     key_upΪ1ʱ  ֧        Ϊ0ʱ֧      
void key_scan(u8 key1_up,u8 key2_up,u8 key3_up) 
{
	if(key1==0)
	{
		delay_ms(50);
		if(key1==0)
		{
			while(key1==0 && key1_up);
			set_flag=1;
			OLED_Clear();
		}
	}
	if(key2==0)
	{
		delay_ms(50);
		if(key2==0)
		{
			while(key2==0&&key2_up);
			add_flag=1;
		}
	}
	if(key3==0)
	{
		delay_ms(50);
		if(key3==0)	
		{
			while(key3==0&&key3_up);
			dec_flag=1;
		}
	}
}
