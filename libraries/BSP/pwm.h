#ifndef pwm_h
#define pwm_h

#include "zf_common_headfile.h"


//#define Motor540  //
#define BLDC  //


/*****
PWM1   PWM  
PWM2   3.3 
PWM3   GND
PWM4   DIR
*****/

#define MotorDirPin  P21_2//P33_8

#define MotorTIM    ATOM0_CH2_P21_4//ATOM2_CH0_P33_10
#define ServoTIM    ATOM0_CH7_P20_8//ATOM0_CH1_P33_9

#ifdef BLDC
#define MotorFre 1000
#endif
#ifdef Motor540
#define MotorFre 12000
#endif

#define servo_remote_duty out[0]//1640 1184 768
#define motor_remote_duty out[1]//1968  1168  368
#define button_remote     out[2]//双值按键192 1792
#define drive_remote_mode out[3]//三值按键192 992 1792
//#define button_remote     out[2]//双值按键192 1792

#define CH1                     (P33_4)      //右 左200右100
#define CH2                     (P33_4)      //左 上200下100
#define CH3                     (P33_4)      //前100 中145 后195
#define CH4                     (P33_4)      //不按100-5 按了200-5
typedef struct
{
    float ServoDuty;

    float ServoMax;
    float ServoMid;
    float ServoMin;

    float MotoDuty;
    float MotoDir;
}PwmInf;

extern PwmInf PwmInfNode;
extern float out[7];


void PWMInit(void);    //PWM初始化
void pwm_input_init(void);//输入捕获初始化
void remotedate_scan(void);// 通道扫描
void MotoPWMSet(uint32 duty); //电机设占空比
void ClosedloopControl(void);  //540闭环控制

void ServoPWMSet(void);      //舵机设占空比
#endif

