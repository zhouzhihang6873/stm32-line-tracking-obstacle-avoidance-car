#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"

#define MPU6050_SCL_PIN GPIO_Pin_6
#define MPU6050_SDA_PIN GPIO_Pin_7
#define MPU6050_GPIO    GPIOB

u8 MPU6050_Init(void);
void MPU6050_CalibrateGyroZ(u16 samples);
float MPU6050_GetGyroZDps(void);

#endif
