#ifndef ENCODER_H
#define ENCODER_H

#include "zf_common_headfile.h"

#define BLDC

#ifdef BLDC
#define PULSE		1000//1000
#endif
#ifdef Motor540
#define PULSE       100//1000
#endif

//#define EN_Length 	0.19607843 //m
#define EN_Length      0.75 //0.147//0.024  //m

#define ENCODER_TIM     TIM5_ENCOEDER
#define ENCODER_APin    TIM5_ENCOEDER_CH1_P10_3//P21_5//TIM5_ENCOEDER_CH1_P10_3//P21_5
#define ENCODER_BPin    TIM5_ENCOEDER_CH2_P10_1//P21_3//TIM5_ENCOEDER_CH2_P10_1//P21_3
#define ENCODER_DIR
//#define ENCODER_TIM     TIM2_ENCOEDER
//#define ENCODER_APin    TIM2_ENCOEDER_CH2_P33_6//TIM2_ENCOEDER_CH1_P33_7//P21_5//TIM5_ENCOEDER_CH1_P10_3//P21_5
//#define ENCODER_BPin    TIM2_ENCOEDER_CH1_P33_7//P21_3//TIM5_ENCOEDER_CH2_P10_1//P21_3
#define ENCODER_DIR


//编码器结构体
typedef struct
{
	int Encoder;
	int Dir;
	float Speed;
	int speed;
	int Roll;
	int LastRoll;//新滚
	int exproll;//我期望它滚多少圈
	int Last_Point_Roll;
	int EncoderSum;
	float expspeed;

}EncoderDataNode;

extern EncoderDataNode EncoderData;

extern void EncoderInit(void);
extern void EncoderDataGet(void);

#endif
