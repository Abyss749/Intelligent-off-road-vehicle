/*
 * control.h
 *
 *  Created on: 2023年6月14日
 *      Author: Oldartist
 */

#ifndef LIBRARIES_API_CONTROL_H_
#define LIBRARIES_API_CONTROL_H_
#include "zf_common_headfile.h"

#define THROTTLE_MIN       200
#define THROTTLE_MAX       2000
#define STEERING_MIN       608
#define STEERING_MAX       1768


typedef enum
{
    Clockwise,
    Counterclockwise
}RadiusClosed_Pattern;
extern RadiusClosed_Pattern RadiusClosed_pattern;

void RemoteControl(void);  //遥控
void main_RemoteControl(void);
void RadiusClosed_control(void);//半径闭环控制

void AngleClose_Control(void);//角度闭环
void fuzzyPID_Control(void);
void NeuralPID_Control(void);
void Cascade_Control(void);//串级pid

void Cascade_Zerogyro_Z_Control(void);//串级0角速度控制pid
float map_steering(float ch_value);



#endif /* LIBRARIES_API_CONTROL_H_ */
