#ifndef __MOTOR_H
#define __MOTOR_H
#include "sys.h"

#define IN1 PAout(7)
#define IN2 PAout(4)
#define IN3 PAout(6)
#define IN4 PAout(5)

void motor_init(void);
void TIM_PWM_Init(u16 arr,u16 psc);
void Motor_Set(int left_speed, int right_speed);
u8 Motor_GetAveragePwm(void);
void go(u8 x,u8 y);
void back(u8 x,u8 y);
void turn_right(u8 x,u8 y);
void turn_left(u8 x,u8 y);
void stop(void);

#endif
