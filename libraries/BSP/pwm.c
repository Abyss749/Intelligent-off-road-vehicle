  //
//  pwm.c
//  camera smartcar
//
//  Copyright 漏 2019骞� 璧涘崥鏅鸿兘杞﹀疄楠屽. All rights reserved.
//

#include "pwm.h"

PwmInf PwmInfNode;


void MotoPWMSet(uint32 duty)
{
	PwmInfNode.MotoDuty = (float)duty;
	if (PwmInfNode.MotoDuty>8000)
		PwmInfNode.MotoDuty=8000;
	if (PwmInfNode.MotoDuty<0)
	    PwmInfNode.MotoDuty = -PwmInfNode.MotoDuty;
	pwm_set_duty(MotorTIM,PwmInfNode.MotoDuty);
	gpio_set(MotorDirPin,PwmInfNode.MotoDir);
}

void ServoPWMSet(void)
{
	if (PwmInfNode.ServoDuty>=PwmInfNode.ServoMax)
		PwmInfNode.ServoDuty=PwmInfNode.ServoMax;
	if (PwmInfNode.ServoDuty<=PwmInfNode.ServoMin)
		PwmInfNode.ServoDuty=PwmInfNode.ServoMin;
	pwm_set_duty (ServoTIM,PwmInfNode.ServoDuty);
}
void PWMInit(void)   
{
	PwmInfNode.ServoMax  = 920;//550;//890;
	PwmInfNode.ServoMid  = 714;//325;//788;
	PwmInfNode.ServoMin  = 520;//100;//690;
    PwmInfNode.ServoDuty = PwmInfNode.ServoMid;

	PwmInfNode.MotoDuty = 0;
	PwmInfNode.MotoDir  = 1;

	gpio_init(MotorDirPin,GPO,PwmInfNode.MotoDir,GPO_PUSH_PULL);
	pwm_init(MotorTIM,1000,PwmInfNode.MotoDuty);           //初始化电机PWM通道
	pwm_init(ServoTIM,50,PwmInfNode.ServoDuty);              //初始化舵机PWM通道
}

/**
 * @description: drv8701e电机控速
 * @Author:  Young
 * @param:   void
 * @return:  void
 *
 */
void ClosedloopControl(void)
{
//    static float ErrSum,ResSum;
//    ErrSum+=CalcInrcPidOut(&PID540,EncoderData.expspeed,EncoderData.Encoder);
//    if (ErrSum>0)
//        PwmInfNode.MotoDir=0;
//    else
//        PwmInfNode.MotoDir=1;
//    if (ErrSum>=8)
//    {
//        ErrSum = 8;
//    }
//    if (ErrSum<=-8)
//    {
//        ErrSum = -8;
//    }
//    ResSum = _ifabs(ErrSum);
//
//    MotoPWMSet(ResSum);
}
void pwm_input_init(void)
{
    gpio_init(CH1, GPI, GPIO_LOW, GPI_PULL_UP);
    gpio_init(CH2, GPI, GPIO_LOW, GPI_PULL_UP);
    gpio_init(CH3, GPI, GPIO_LOW, GPI_PULL_UP);
    gpio_init(CH4, GPI, GPIO_LOW, GPI_PULL_UP);
}
/*
 * 限幅滤波
 just 一个模板 用的时候得改个函数名和宏定义名称
 *
 */
float Pwminput_Amplitude_Limit_Filter(float input,float limit)
{
    static float Last_Output;
    float Output;
    if(Last_Output-input>=10)
    {
        Output=Last_Output;
    }else
    {
        Output=input;
    }
    Last_Output=input;
    return Output;
}
int16 pin_map[4] = {CH1, CH2, CH3, CH4};
//各通道高电平计数变量
float count[4];
//各通道高电平计数输出
float out[7];
#define Servo_Buf_Length 2
void remotedate_scan(void)                 // 通道扫描
{
//    static float Servo_OutBuf[Servo_Buf_Length];
//如果收到一帧数据
  if(1 == uart_receiver.finsh_flag){
    for(int i = 0; i < 6; i ++)
    {
      out[i] = (float)uart_receiver.channel[i];
    }
  }
}
//void remotedate_scan(void)                 // 通道扫描
//{
////    static float Servo_OutBuf[Servo_Buf_Length];
//    for(int i = 0; i < 4; i ++)
//    {
//        if(gpio_get_level(pin_map[i]))
//        {
//            count[i]+=1;
//        }
//        else if(count[i] > 0)
//        {
//            if(i==0)
//            {
//                count[i]=Pwminput_Amplitude_Limit_Filter(count[i],15);
//            }
//            out[i] = count[i];
//            count[i] = 0;
//        }
//    }
//}
