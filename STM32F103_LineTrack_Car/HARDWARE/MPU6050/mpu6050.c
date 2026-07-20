#include "mpu6050.h"
#include "delay.h"

#define MPU6050_ADDR        0xD0
#define MPU6050_SMPLRT_DIV  0x19
#define MPU6050_CONFIG      0x1A
#define MPU6050_GYRO_CONFIG 0x1B
#define MPU6050_PWR_MGMT_1  0x6B
#define MPU6050_WHO_AM_I    0x75
#define MPU6050_GYRO_ZOUT_H 0x47

static float gyro_z_offset = 0.0f;

static void MPU6050_SDA_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = MPU6050_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MPU6050_GPIO, &GPIO_InitStructure);
}

static void MPU6050_SDA_In(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    GPIO_InitStructure.GPIO_Pin = MPU6050_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(MPU6050_GPIO, &GPIO_InitStructure);
}

static void MPU6050_I2C_Delay(void)
{
    delay_us(3);
}

static void MPU6050_SCL(u8 value)
{
    if(value)
    {
        GPIO_SetBits(MPU6050_GPIO, MPU6050_SCL_PIN);
    }
    else
    {
        GPIO_ResetBits(MPU6050_GPIO, MPU6050_SCL_PIN);
    }
}

static void MPU6050_SDA(u8 value)
{
    if(value)
    {
        GPIO_SetBits(MPU6050_GPIO, MPU6050_SDA_PIN);
    }
    else
    {
        GPIO_ResetBits(MPU6050_GPIO, MPU6050_SDA_PIN);
    }
}

static u8 MPU6050_ReadSDA(void)
{
    return GPIO_ReadInputDataBit(MPU6050_GPIO, MPU6050_SDA_PIN);
}

static void MPU6050_I2C_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = MPU6050_SCL_PIN | MPU6050_SDA_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(MPU6050_GPIO, &GPIO_InitStructure);

    MPU6050_SCL(1);
    MPU6050_SDA(1);
}

static void MPU6050_I2C_Start(void)
{
    MPU6050_SDA_Out();
    MPU6050_SDA(1);
    MPU6050_SCL(1);
    MPU6050_I2C_Delay();
    MPU6050_SDA(0);
    MPU6050_I2C_Delay();
    MPU6050_SCL(0);
}

static void MPU6050_I2C_Stop(void)
{
    MPU6050_SDA_Out();
    MPU6050_SCL(0);
    MPU6050_SDA(0);
    MPU6050_I2C_Delay();
    MPU6050_SCL(1);
    MPU6050_SDA(1);
    MPU6050_I2C_Delay();
}

static u8 MPU6050_I2C_WaitAck(void)
{
    u8 timeout = 0;

    MPU6050_SDA_In();
    MPU6050_SDA(1);
    MPU6050_I2C_Delay();
    MPU6050_SCL(1);
    MPU6050_I2C_Delay();

    while(MPU6050_ReadSDA())
    {
        timeout++;
        if(timeout > 250)
        {
            MPU6050_I2C_Stop();
            return 1;
        }
    }

    MPU6050_SCL(0);
    MPU6050_SDA_Out();
    return 0;
}

static void MPU6050_I2C_Ack(void)
{
    MPU6050_SCL(0);
    MPU6050_SDA_Out();
    MPU6050_SDA(0);
    MPU6050_I2C_Delay();
    MPU6050_SCL(1);
    MPU6050_I2C_Delay();
    MPU6050_SCL(0);
}

static void MPU6050_I2C_NAck(void)
{
    MPU6050_SCL(0);
    MPU6050_SDA_Out();
    MPU6050_SDA(1);
    MPU6050_I2C_Delay();
    MPU6050_SCL(1);
    MPU6050_I2C_Delay();
    MPU6050_SCL(0);
}

static void MPU6050_I2C_SendByte(u8 data)
{
    u8 i;

    MPU6050_SDA_Out();
    MPU6050_SCL(0);

    for(i = 0; i < 8; i++)
    {
        MPU6050_SDA((data & 0x80) ? 1 : 0);
        data <<= 1;
        MPU6050_I2C_Delay();
        MPU6050_SCL(1);
        MPU6050_I2C_Delay();
        MPU6050_SCL(0);
        MPU6050_I2C_Delay();
    }
}

static u8 MPU6050_I2C_ReadByte(u8 ack)
{
    u8 i;
    u8 data = 0;

    MPU6050_SDA_In();

    for(i = 0; i < 8; i++)
    {
        MPU6050_SCL(0);
        MPU6050_I2C_Delay();
        MPU6050_SCL(1);
        data <<= 1;
        if(MPU6050_ReadSDA())
        {
            data++;
        }
        MPU6050_I2C_Delay();
    }

    if(ack)
    {
        MPU6050_I2C_Ack();
    }
    else
    {
        MPU6050_I2C_NAck();
    }

    return data;
}

static u8 MPU6050_WriteReg(u8 reg, u8 data)
{
    MPU6050_I2C_Start();
    MPU6050_I2C_SendByte(MPU6050_ADDR);
    if(MPU6050_I2C_WaitAck()) return 1;
    MPU6050_I2C_SendByte(reg);
    if(MPU6050_I2C_WaitAck()) return 1;
    MPU6050_I2C_SendByte(data);
    if(MPU6050_I2C_WaitAck()) return 1;
    MPU6050_I2C_Stop();
    return 0;
}

static u8 MPU6050_ReadReg(u8 reg)
{
    u8 data;

    MPU6050_I2C_Start();
    MPU6050_I2C_SendByte(MPU6050_ADDR);
    MPU6050_I2C_WaitAck();
    MPU6050_I2C_SendByte(reg);
    MPU6050_I2C_WaitAck();

    MPU6050_I2C_Start();
    MPU6050_I2C_SendByte(MPU6050_ADDR | 0x01);
    MPU6050_I2C_WaitAck();
    data = MPU6050_I2C_ReadByte(0);
    MPU6050_I2C_Stop();

    return data;
}

static short MPU6050_ReadGyroZRaw(void)
{
    u8 high;
    u8 low;

    high = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_H);
    low = MPU6050_ReadReg(MPU6050_GYRO_ZOUT_H + 1);

    return (short)((high << 8) | low);
}

u8 MPU6050_Init(void)
{
    u8 id;

    MPU6050_I2C_Init();
    delay_ms(100);

    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x00);
    delay_ms(10);
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x09);
    MPU6050_WriteReg(MPU6050_CONFIG, 0x03);
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x00);

    id = MPU6050_ReadReg(MPU6050_WHO_AM_I);
    return (id == 0x68) ? 0 : 1;
}

void MPU6050_CalibrateGyroZ(u16 samples)
{
    u16 i;
    float sum = 0.0f;

    if(samples == 0)
    {
        samples = 1;
    }

    for(i = 0; i < samples; i++)
    {
        sum += (float)MPU6050_ReadGyroZRaw() / 131.0f;
        delay_ms(5);
    }

    gyro_z_offset = sum / samples;
}

float MPU6050_GetGyroZDps(void)
{
    return ((float)MPU6050_ReadGyroZRaw() / 131.0f) - gyro_z_offset;
}
