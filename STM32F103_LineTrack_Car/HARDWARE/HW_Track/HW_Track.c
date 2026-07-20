#include "HW_Track.h"
#include "MOTOR.h"

static u8 track_curve_mode = 0;

void HW_Track_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 | GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

void HW_Track_SetCurveMode(u8 enable)
{
    track_curve_mode = enable ? 1 : 0;
}

void HW_Track(void)
{
    u8 left_black = (TRACK_LEFT == TRACK_BLACK_LEVEL);
    u8 right_black = (TRACK_RIGHT == TRACK_BLACK_LEVEL);
    int base_speed;
    int turn_fast;
    int turn_slow;
    int search_speed;

    if(track_curve_mode)
    {
        base_speed = TRACK_CURVE_BASE_SPEED;
        turn_fast = TRACK_CURVE_TURN_FAST;
        turn_slow = TRACK_CURVE_TURN_SLOW;
        search_speed = TRACK_CURVE_SEARCH_SPEED;
    }
    else
    {
        base_speed = TRACK_STRAIGHT_BASE_SPEED;
        turn_fast = TRACK_STRAIGHT_TURN_FAST;
        turn_slow = TRACK_STRAIGHT_TURN_SLOW;
        search_speed = TRACK_STRAIGHT_SEARCH_SPEED;
    }

    if(!left_black && !right_black)
    {
        Motor_Set(base_speed, base_speed);
    }
    else if(left_black && !right_black)
    {
        Motor_Set(turn_fast, turn_slow);
    }
    else if(!left_black && right_black)
    {
        Motor_Set(turn_slow, turn_fast);
    }
    else
    {
        Motor_Set(search_speed, search_speed);
    }
}
