#include "IRC.h"
/**************************星一工作室***************************
声明：本程序只供学习使用，未经作者许可，不得用于其它任何用途
型号：STM32F103C8T6
公众号：星一电子工作室			   
B站教程号：星一工作室
***************************星一工作室***************************/ 	  

u32 hw_jsm;	  // 定义一个32位数据变量，保存接收码
u8 hw_jsbz;  // 定义一个8位数据的变量，用于指示接收标志
u8 remote_val = 17;


//移植时请注意更改以下标注 //*移植时更改的内容*

/*
 *==============================================================================
 *函数名称：Drv_Hw_Init
 *函数功能：初始化红外遥控模块
 *输入参数：无
 *返回值：无
 *备  注：红外端口初始化函数，时钟端口及外部中断初始化
 *==============================================================================
 */
void Drv_Hw_Init (void)
{
	// 结构体定义
	GPIO_InitTypeDef GPIO_InitStructure;
	EXTI_InitTypeDef EXTI_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	// 开启时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_AFIO,ENABLE);

	// 配置GPIO结构体
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_1;   // 红外接收  //*移植时更改的内容*
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;   // 上拉输入模式
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource1);  //*移植时更改的内容*
	// 选择GPIO管脚用作外部中断线路
	EXTI_ClearITPendingBit(EXTI_Line1);  //*移植时更改的内容*
	
	// 配置外部中断
	EXTI_InitStructure.EXTI_Line=EXTI_Line1; //*移植时更改的内容*
	EXTI_InitStructure.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger=EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd=ENABLE;
	EXTI_Init(&EXTI_InitStructure); 

	// 配置NVIC结构体
	NVIC_InitStructure.NVIC_IRQChannel = EXTI1_IRQn;  //*移植时更改的内容*
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 15;   // 抢占优先级为0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;   // 响应优先级为1
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;   // 使能
	NVIC_Init(&NVIC_InitStructure);
}

/*
 *==============================================================================
 *函数名称：Drv_Hw_RecordHightTime
 *函数功能：记录高电平持续时间并返回
 *输入参数：无
 *返回值：t：高电平持续时间
 *备  注：无
 *==============================================================================
 */
u8 Drv_Hw_RecordHightTime (void)
{
	u8 t = 0;
	while(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1) == 1)   // 高电平  //*移植时更改的内容*
	{
		t ++;
		delay_us(20);
		if(t >= 250)
		{
			return t;   // 超时溢出
		}
	}
	return t;
}

/*
 *==============================================================================
 *函数名称：Med_Hw_ReadKeyValue
 *函数功能：读取键值
 *输入参数：无
 *返回值：红外键值
 *备  注：每一个键值是测试出来的，不同遥控器键值可能不同
 *==============================================================================
 */
/*
1  2  3    1  2  3
4  5  6    4  5  6
7  8  9    7  8  9
*  0  #    10 0  11
	 ↑         13
← ok →   15 12 16
	 ↓         14

*/

void Med_Hw_ReadKeyValue (void)
{
	if(hw_jsm == 0x00FF9867)
	{
		hw_jsm = 0;
		remote_val = 0;
		return;
	}
	else if(hw_jsm == 0x00FFA25D)
	{
		hw_jsm = 0;
		remote_val = 1;
		return;
	}
	else if(hw_jsm == 0x00FF629D)
	{
		hw_jsm = 0;
		remote_val = 2;
		return;
	}
	else if(hw_jsm == 0x00FFE21D)
	{
		hw_jsm = 0;
		remote_val = 3;
		return;
	}
	else if(hw_jsm == 0x00FF22DD)
	{
		hw_jsm = 0;
		remote_val = 4;
		return;
	}
	else if(hw_jsm == 0x00FF02FD)
	{
		hw_jsm = 0;
		remote_val = 5;
		return;
	}
	else if(hw_jsm == 0x00FFC23D)
	{
		hw_jsm = 0;
		remote_val = 6;
		return;
	}
	else if(hw_jsm == 0x00FFE01F)
	{
		hw_jsm = 0;
		remote_val = 7;
		return;
	}
	else if(hw_jsm == 0x00FFA857)
	{
		hw_jsm = 0;
		remote_val = 8;
		return;
	}
	else if(hw_jsm == 0x00FF906F)
	{
		hw_jsm = 0;
		remote_val = 9;
		return;
	}
	else if(hw_jsm == 0x00FF6897)   // 按键*按下
	{
		hw_jsm = 0;
		remote_val = 10;
		return;
	}
	else if(hw_jsm == 0x00FFB04F)   // 按键#按下
	{
		hw_jsm = 0;
		remote_val = 11;
		return;
	}
	else if(hw_jsm == 0x00FF38C7)   // 按键OK按下
	{
		hw_jsm = 0;
		remote_val = 12;
		return;
	}
	
	else if(hw_jsm == 0x00FF18E7)   // 按键"上"按下
	{
		hw_jsm = 0;
		remote_val = 13;
		return;
	}
	else if(hw_jsm == 0x00FF4AB5)   // 按键"下"按下
	{
		hw_jsm = 0;
		remote_val = 14;
		return;
	}
	else if(hw_jsm == 0x00FF10EF)   // 按键"左"按下
	{
		hw_jsm = 0;
		remote_val = 15;
		return;
	}
	else if(hw_jsm == 0x00FF5AA5)   // 按键"右"按下
	{
		hw_jsm = 0;
		remote_val = 16;
		return;
	}
}


/*
 *==============================================================================
 *函数名称：EXTI15_10_IRQHandler
 *函数功能：外部中断服务函数
 *输入参数：无
 *返回值：无
 *备  注：无
 *==============================================================================
 */
void EXTI1_IRQHandler(void)   // 红外遥控外部中断  //*移植时更改的内容*
{
	u8 Tim = 0,Ok = 0,Data,Num = 0;

   while(1)
   {
	   	if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_1) == 1)  //*移植时更改的内容*
		{
			 Tim = Drv_Hw_RecordHightTime();   //获得此次高电平时间

			 if(Tim>=250)
			 {
				 break;   // 不是有用的信号
			 }

			 if(Tim >= 200 && Tim < 250)
			 {
			 	Ok = 1;   // 收到起始信号
			 }
			 else if(Tim >= 60 && Tim < 90)
			 {
			 	Data = 1;   // 收到数据 1
			 }
			 else if(Tim >= 10 && Tim < 50)
			 {
			 	Data = 0;   // 收到数据 0
			 }
			 
			 if(Ok == 1)
			 {
			 	hw_jsm <<= 1;
				hw_jsm += Data;

				 // 接收完成
				if(Num >= 32)
				{
					hw_jsbz = 1;
				  	break;
				}
			 }
			 Num ++;
		}
   }
	 
	 // 清除中断标志位
   EXTI_ClearITPendingBit(EXTI_Line1);	//*移植时更改的内容*
}




