#include "stm32f10x.h"
#include "delay.h"
#include "lcd.h"
#include "timer.h"
#include "MOTOR.h"
#include "HW_Track.h"
#include "wave.h"
#include "mpu6050.h"

#define OBSTACLE_STOP_CM 20
#define A_STOP_DEG 360.0f
#define A_STOP_MS 10000
#define LAP_TARGET_DEG 720.0f
#define GYRO_DEADBAND_DPS 3.0f
#define STRAIGHT_ANGLE_WINDOW 20.0f
#define POINT_BEEP_MS 500
#define POINT_BEEP_COOLDOWN_MS 800
#define SPEED_MPS_PER_PWM 0.0042f
#define BEEP_ON  GPIO_ResetBits(GPIOA, GPIO_Pin_11)
#define BEEP_OFF GPIO_SetBits(GPIOA, GPIO_Pin_11)
#define RED_LED_ON  GPIO_SetBits(GPIOA, GPIO_Pin_0)
#define RED_LED_OFF GPIO_ResetBits(GPIOA, GPIO_Pin_0)

static void Beep_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    BEEP_OFF;
}

static void RedLed_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    RED_LED_OFF;
}

static float AbsFloat(float value)
{
    return (value >= 0.0f) ? value : -value;
}

static float GetLapAngle(float yaw_abs)
{
    while(yaw_abs >= 360.0f)
    {
        yaw_abs -= 360.0f;
    }

    return yaw_abs;
}

static u8 GetTrackCurveModeByAngle(float yaw_abs)
{
    float lap_angle = GetLapAngle(yaw_abs);
    u8 on_ab_straight = (lap_angle <= STRAIGHT_ANGLE_WINDOW) ||
                        (lap_angle >= (360.0f - STRAIGHT_ANGLE_WINDOW));
    u8 on_cd_straight = (lap_angle >= (180.0f - STRAIGHT_ANGLE_WINDOW)) &&
                        (lap_angle <= (180.0f + STRAIGHT_ANGLE_WINDOW));

    return (on_ab_straight || on_cd_straight) ? 0 : 1;
}

int main(void)
{
    float distance;
    float gyro_z;
    float yaw_sum = 0.0f;
    float yaw_abs = 0.0f;
    float speed_mps = 0.0f;
    float distance_m = 0.0f;
    float dt;
    u32 run_ms = 0;
    u32 last_display_tick = 0;
    u32 last_gyro_tick = 0;
    u32 now_tick;
    u32 dt_ms;
    u32 point_beep_until = 0;
    u32 last_point_beep_tick = 0;
    u32 a_stop_until = 0;
    u8 a_stop_done = 0;
    u8 curve_mode = 0;
    u8 last_curve_mode = 0;
    u8 curve_mode_ready = 0;
    u8 is_running;

    delay_init();
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    OLED_Init();
    OLED_Clear();
    OLED_ShowString(0, 0, "T:", 16);
    OLED_ShowString(64, 0, "s", 16);
    OLED_ShowString(0, 2, "V:", 16);
    OLED_ShowString(48, 2, "cm/s", 16);
    OLED_ShowString(0, 4, "D:", 16);
    OLED_ShowString(56, 4, "cm", 16);

    TIM2_Int_Init(71, 9999);
    TIM_PWM_Init(100, 8);
    motor_init();
    HW_Track_init();
    CH_SR04_Init();
    Beep_Init();
    RedLed_Init();

    stop();
    OLED_ShowString(0, 6, "MPU Cal...", 16);
    if(MPU6050_Init())
    {
        OLED_ShowString(0, 6, "MPU Error", 16);
        while(1)
        {
            stop();
            BEEP_ON;
        }
    }
    MPU6050_CalibrateGyroZ(300);
    OLED_ShowString(0, 6, "          ", 16);

    delay_ms(1000);
    last_display_tick = GetTick();
    last_gyro_tick = last_display_tick;

    while(1)
    {
        is_running = 0;
        distance = Senor_Using();
        now_tick = GetTick();
        dt_ms = now_tick - last_gyro_tick;
        dt = (float)dt_ms / 1000.0f;
        last_gyro_tick = now_tick;

        if(distance > 0 && distance <= OBSTACLE_STOP_CM)
        {
            stop();
            BEEP_ON;
            RED_LED_ON;
            point_beep_until = 0;
            speed_mps = 0.0f;
        }
        else if(a_stop_until != 0 && now_tick < a_stop_until)
        {
            stop();
            BEEP_OFF;
            RED_LED_OFF;
            point_beep_until = 0;
            speed_mps = 0.0f;
        }
        else if(a_stop_until != 0)
        {
            a_stop_until = 0;
            OLED_ShowString(0, 6, "          ", 16);
        }
        else
        {
            speed_mps = (float)Motor_GetAveragePwm() * SPEED_MPS_PER_PWM;
            distance_m += speed_mps * dt;

            gyro_z = MPU6050_GetGyroZDps();
            if(gyro_z > GYRO_DEADBAND_DPS || gyro_z < -GYRO_DEADBAND_DPS)
            {
                yaw_sum += gyro_z * dt;
            }

            yaw_abs = AbsFloat(yaw_sum);
            curve_mode = GetTrackCurveModeByAngle(yaw_abs);
            HW_Track_SetCurveMode(curve_mode);

            if(!curve_mode_ready)
            {
                last_curve_mode = curve_mode;
                curve_mode_ready = 1;
            }
            else if(curve_mode != last_curve_mode)
            {
                last_curve_mode = curve_mode;
                if(now_tick - last_point_beep_tick >= POINT_BEEP_COOLDOWN_MS)
                {
                    point_beep_until = now_tick + POINT_BEEP_MS;
                    last_point_beep_tick = now_tick;
                }
            }

            if(!a_stop_done && yaw_abs >= A_STOP_DEG)
            {
                a_stop_done = 1;
                a_stop_until = now_tick + A_STOP_MS;
                point_beep_until = 0;
                speed_mps = 0.0f;
                stop();
                BEEP_OFF;
                RED_LED_OFF;
                OLED_ShowString(0, 6, "A stop 10s", 16);
            }
            else
            {
                if(yaw_abs >= LAP_TARGET_DEG)
                {
                    stop();
                    OLED_ShowString(0, 6, "Done 2 laps", 16);
                    while(1)
                    {
                        stop();
                        BEEP_OFF;
                        RED_LED_OFF;
                    }
                }

                HW_Track();
                if(now_tick < point_beep_until)
                {
                    BEEP_ON;
                    RED_LED_ON;
                }
                else
                {
                    BEEP_OFF;
                    RED_LED_OFF;
                }
                is_running = 1;
            }
        }

        if(is_running)
        {
            run_ms += (u32)(dt * 1000.0f);
        }

        if(GetTick() - last_display_tick >= 1000)
        {
            last_display_tick = GetTick();
            OLED_ShowNum(16, 0, run_ms / 1000, 5, 16);
            OLED_ShowNum(16, 2, (u32)(speed_mps * 100.0f), 3, 16);
            OLED_ShowNum(16, 4, (u32)(distance_m * 100.0f), 4, 16);
        }

        delay_ms(2);
    }
}
