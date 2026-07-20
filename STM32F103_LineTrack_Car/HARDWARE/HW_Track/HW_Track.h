#ifndef __HW_TRACK_H
#define __HW_TRACK_H

#include "sys.h"

#define TRACK_RIGHT PBin(12)
#define TRACK_LEFT  PBin(15)

/* Black line mode: this sensor set outputs 1 on black, 0 on white. */
#define TRACK_BLACK_LEVEL 1

#define TRACK_STRAIGHT_BASE_SPEED   90
#define TRACK_STRAIGHT_TURN_FAST    85
#define TRACK_STRAIGHT_TURN_SLOW    45
#define TRACK_STRAIGHT_SEARCH_SPEED 75

#define TRACK_CURVE_BASE_SPEED      68
#define TRACK_CURVE_TURN_FAST       65
#define TRACK_CURVE_TURN_SLOW       35
#define TRACK_CURVE_SEARCH_SPEED    58

void HW_Track_init(void);
void HW_Track_SetCurveMode(u8 enable);
void HW_Track(void);

#endif
