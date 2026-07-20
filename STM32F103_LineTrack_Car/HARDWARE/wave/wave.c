#include "wave.h"

#include "stm32f10x.h"
#include "delay.h"
#include "usart.h"
/**************************星一工作室***************************
声明：本程序只供学习使用，未经作者许可，不得用于其它任何用途
型号：STM32F103C8T6
公众号：星一电子工作室			   
B站教程号：星一工作室
***************************星一工作室***************************/ 	  

float length;

/*记录定时器溢出次数*/
int overcount=0;
int z;
int a[8];

#define HCSR04_TIMEOUT_US 30000
/*设置中断优先级*/
void NVIC_Config(void)
{
	NVIC_InitTypeDef NVIC_InitStructer;

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

	NVIC_InitStructer.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStructer.NVIC_IRQChannelSubPriority=0;
	NVIC_InitStructer.NVIC_IRQChannel=TIM4_IRQn;
	NVIC_InitStructer.NVIC_IRQChannelCmd=ENABLE;

	NVIC_Init(&NVIC_InitStructer);
}

/*初始化模块的GPIO以及初始化定时器TIM2*/
void CH_SR04_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructer;
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructer;

	RCC_APB2PeriphClockCmd(RCC_HCSR04, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);

	/*TRIG触发信号*/
	GPIO_InitStructer.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStructer.GPIO_Pin=TRIG_PIN;
	GPIO_Init(GPIO_HCSR04, &GPIO_InitStructer);

	/*ECOH回响信号*/
	GPIO_InitStructer.GPIO_Mode=GPIO_Mode_IN_FLOATING;
	GPIO_InitStructer.GPIO_Pin=ECHO_PIN;
	GPIO_Init(GPIO_HCSR04, & GPIO_InitStructer);

	/*定时器TIM2初始化*/
	TIM_DeInit(TIM4);
	TIM_TimeBaseInitStructer.TIM_Period=999;//定时周期为1000
	TIM_TimeBaseInitStructer.TIM_Prescaler=71; //分频系数72
	TIM_TimeBaseInitStructer.TIM_ClockDivision=TIM_CKD_DIV1;//不分频
	TIM_TimeBaseInitStructer.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStructer);

	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);//开启更新中断
	NVIC_Config();
	TIM_Cmd(TIM4,DISABLE);//关闭定时器使能

}



float Senor_Using(void)
{
	float length=0,sum=0;
	u16 tim;
	u32 timeout;
	u8 i=0;
	/*测5次数据计算一次平均值*/
	while(i!=1)
	{
//		PBout(14)=1;//拉高信号，作为触发信号
		TIM4->CNT=0;
		overcount=0;
		GPIO_SetBits(GPIO_HCSR04,TRIG_PIN);
		delay_us(20);//高电平信号超过10us
//		PBout(14)=0;
		GPIO_ResetBits(GPIO_HCSR04,TRIG_PIN);
		/*等待回响信号*/
		timeout = HCSR04_TIMEOUT_US;
		while(GPIO_ReadInputDataBit(GPIO_HCSR04,ECHO_PIN)==RESET)
		{
			if(timeout-- == 0)
			{
				TIM_Cmd(TIM4,DISABLE);
				TIM4->CNT=0;
				overcount=0;
				return 0;
			}
			delay_us(1);
		}
		TIM_Cmd(TIM4,ENABLE);//回响信号到来，开启定时器计数

		i+=1; //每收到一次回响信号+1，收到5次就计算均值
		timeout = HCSR04_TIMEOUT_US;
		while(GPIO_ReadInputDataBit(GPIO_HCSR04,ECHO_PIN)==SET)
		{
			if(timeout-- == 0)
			{
				TIM_Cmd(TIM4,DISABLE);
				TIM4->CNT=0;
				overcount=0;
				return 0;
			}
			delay_us(1);
		}//回响信号消失
		TIM_Cmd(TIM4,DISABLE);//关闭定时器

		tim=TIM_GetCounter(TIM4);//获取计TIM2数寄存器中的计数值，一边计算回响信号时间

		length=(tim+overcount*1000)/58.0;//通过回响信号计算距离

		sum=length+sum;
		TIM4->CNT=0;//将TIM2计数寄存器的计数值清零
		overcount=0;//中断溢出次数清零
		delay_ms(3);
	}
	length=sum;
	return length;//距离作为函数返回值
}



void TIM4_IRQHandler(void) 
{
	if(TIM_GetITStatus(TIM4,TIM_IT_Update)!=RESET)
	{
		TIM_ClearITPendingBit(TIM4,TIM_IT_Update);
		overcount++;

	}
}
