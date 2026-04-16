#ifndef __VOFA_H
#define __VOFA_H


/*
 *  H File Name : VOFA.h
 *  Author : Young 
 *  File Brief : 上位机
 *  Date : 2022/2/21
 *  Copyright @2022年 赛博智能车实验室. All rights reserved.
 */

#include "zf_common_headfile.h"


void VofaSendData(float data1,float data2,float data3,float data4,float data5 ,uart_index_enum uartn);
void SI24R1process(float * dataorg,u8* datapack);

#endif

