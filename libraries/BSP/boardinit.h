/*
 *  H File Name : boardinit.h
 *  Author : Young 
 *  File Brief : 硬件初始化封装
 *  Date : 2022/1/23
 *  Copyright @2022年 赛博智能车实验室. All rights reserved.
 */
#ifndef __BOARDINIT_H
#define __BOARDINIT_H
#include "zf_common_headfile.h"
#include "exfuns.h"
#include "ff.h"
#include "malloc.h"
#define row(x) ((x)*8)
void BoardInit (void);
void position_init(void);//位置初始化
void else_init(void);//其他初始化
void Remote_Reset_Selfcheck(void);
void Mode_init(void);
void SetIrq(void);
int FatfsInit(int num);
void show_bcg(void);
extern  struct PID **pid_vector;
 
 
#endif
