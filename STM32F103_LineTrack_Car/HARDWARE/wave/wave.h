#ifndef __WAVE_H
#define __WAVE_H 

#include "sys.h"
#define ECHO_PIN GPIO_Pin_14
#define TRIG_PIN GPIO_Pin_13
#define GPIO_HCSR04 GPIOB
#define RCC_HCSR04 RCC_APB2Periph_GPIOB
extern float length;

void NVIC_Config(void);
void CH_SR04_Init(void);
float Senor_Using(void);
void get_wave(void);
int get_vag_wave(void);


#endif
