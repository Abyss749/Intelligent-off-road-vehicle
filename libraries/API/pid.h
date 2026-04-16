//
//  pid.h
//  cam_smc_2022
//
//  Created by yang on 2022/1/8.
//  Copyright © 2022年 Cyber01. All rights reserved.
//

//
//本文件包括位置式PID（Positional PID）算法和增量式（incremental PID）PID算法
//用户可可再外部函数声明其结构体和调用本头文件函数来使用两种PID
//位置式PID的参数调节方法：先调节KP，待出现抖动再调节KI（KI一般为0.0几），最后调节KD（KD一般很大）
//增量式PID的参数调节方法：先调节KI，再调节KP（步进电机用增量式PID较好）

#ifndef pid_h
#define pid_h

#include "My_Math.h"

typedef struct
{
    float kp;
    float ki;
    float kd;

    float error_curr;   //褰撳墠璇樊
    float error_last;   //涓婁竴娆＄殑璇樊
    float sum_error;    //璇樊鍜�

    float limit_out_abs; //杈撳嚭闄愬箙
}PosiPidNode;

typedef struct
{
    float Inner_input;
    float Inner_output;
    float Outer_input;
    float Outer_output;
    PosiPidNode Inner_pid;
    PosiPidNode Outer_pid;
}Cascade_PidNode;

//u(k)=u(k)-u(k-1) = Kp*e(k)+ Ki*e(k)+ Kd*[e(k)-e(k-1)]    (k)=e(k)-e(k-1)
typedef struct
{
    float kp;
    float ki;
    float kd;

    float error_curr;   //褰撳墠璇樊锛坋_0锛�
    float error_last;   //涓婁竴娆¤宸�(e_1)
    float error_pre;    //鍓嶄竴娆＄殑鍋忓樊(e_2)

    float limit_out_abs; //杈撳嚭闄愬箙
}InrcPidNode;
typedef struct {
    double Kp, Ki, Kd;     // PID初始增益
    double prev_error;     // 上一误差
    double integral;       // 积分项
    double max_output;     // 控制信号最大值
    double min_output;     // 控制信号最小值
    double learning_rate;  // 学习率
} NeuralNetworkPIDController;
//浣嶇疆寮廝ID
void SetPosiPidParm(PosiPidNode *pid, float kp, float ki, float kd);//璁剧疆浣嶇疆寮廝ID鍙傛暟
float CalcPosiPidOut(PosiPidNode *pid, float expc, float curr);//璁＄畻浣嶇疆寮廝ID杈撳嚭



//澧為噺寮廝ID
void SetInrcPidParm(InrcPidNode *pid, float kp, float ki, float kd);//璁剧疆PID鍙傛暟
float CalcInrcPidOut(InrcPidNode *pid, float expc, float curr);//璁＄畻鐩爣澧為噺
void init_controller(NeuralNetworkPIDController *controller,
                     double Kp_init, double Ki_init, double Kd_init, double lr);
void updatePID(NeuralNetworkPIDController *controller, double error, double error_rate);
double compute(NeuralNetworkPIDController *controller, double setpoint, double actual) ;
extern PosiPidNode Radius_Closed_PID;


extern PosiPidNode Cascade_inner_PID;
extern PosiPidNode Cascade_outer_PID;
extern PosiPidNode StraightPID;
extern PosiPidNode S_ShapePID;
extern PosiPidNode sharpPID;//学长没有这个只有直道和s弯
extern PosiPidNode bumpyPID;//学长没有这个只有直道和s弯
extern PosiPidNode LawnPID;//学长没有这个只有直道和s弯

#endif


