#include "MOTOR.h"

static u8 motor_left_pwm = 0;
static u8 motor_right_pwm = 0;

static u8 Motor_LimitPwm(int speed)
{
    if(speed < 0)
    {
        speed = -speed;
    }
    if(speed > 100)
    {
        speed = 100;
    }
    return (u8)speed;
}

void motor_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_ResetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7);
}

void TIM_PWM_Init(u16 arr,u16 psc)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef TIM_OCInitStructure;

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    TIM_TimeBaseStructure.TIM_Period = arr;
    TIM_TimeBaseStructure.TIM_Prescaler = psc;
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

    TIM_OC3Init(TIM3, &TIM_OCInitStructure);
    TIM_OC4Init(TIM3, &TIM_OCInitStructure);
    TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(TIM3, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
}

void Motor_Set(int left_speed, int right_speed)
{
    u8 left_pwm = Motor_LimitPwm(left_speed);
    u8 right_pwm = Motor_LimitPwm(right_speed);

    if(left_speed > 0)
    {
        IN1 = 0;
        IN2 = 1;
    }
    else if(left_speed < 0)
    {
        IN1 = 1;
        IN2 = 0;
    }
    else
    {
        IN1 = 0;
        IN2 = 0;
    }

    if(right_speed > 0)
    {
        IN3 = 0;
        IN4 = 1;
    }
    else if(right_speed < 0)
    {
        IN3 = 1;
        IN4 = 0;
    }
    else
    {
        IN3 = 0;
        IN4 = 0;
    }

    TIM_SetCompare3(TIM3, left_pwm);
    TIM_SetCompare4(TIM3, right_pwm);
    motor_left_pwm = left_pwm;
    motor_right_pwm = right_pwm;
}

u8 Motor_GetAveragePwm(void)
{
    return (u8)(((u16)motor_left_pwm + motor_right_pwm) / 2);
}

void go(u8 x,u8 y)
{
    Motor_Set(x, y);
}

void back(u8 x,u8 y)
{
    Motor_Set(-x, -y);
}

void turn_right(u8 x,u8 y)
{
    Motor_Set(x, -y);
}

void turn_left(u8 x,u8 y)
{
    Motor_Set(-x, y);
}

void stop(void)
{
    Motor_Set(0, 0);
}
