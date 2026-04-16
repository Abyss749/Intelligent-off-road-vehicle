//
//  pid.c
//  cam_smc_2019
//
//  Created by fukai on 2018/11.
//  Copyright 漏 2018骞� Cyber01. All rights reserved.
//
//
#include "pid.h"

/*结构体初始化*/
PosiPidNode Radius_Closed_PID=
{
        .kp=50,
        .kd=0,
        .limit_out_abs = 360
};
PosiPidNode StraightPID=
{
    .kp=31,//45,
    .kd=0,
    .limit_out_abs = 2000
};
PosiPidNode LawnPID=
{
    .kp=33,//45,
    .kd=0,
    .limit_out_abs = 2000
};
PosiPidNode bumpyPID=
{
    .kp=29,//45,
    .kd=0,
    .limit_out_abs = 2000
};
PosiPidNode sharpPID=
{
    .kp=34,//45,
    .kd=0,
    .limit_out_abs = 4000
};

PosiPidNode S_ShapePID=
{
    .kp=33,//45,
    .kd=0,
    .limit_out_abs = 4000//2000
};


PosiPidNode Cascade_inner_PID=
{
     .kp=20,
     .limit_out_abs = 200
};
PosiPidNode Cascade_outer_PID=
{
      .kp=0,
      .limit_out_abs = 200
};
/**********浣嶇疆寮廝ID閮ㄥ垎**********/
//u(k) = Kp*e(k) + Ki*鈭慹 + Kd*螖e(k) , 寮忎腑螖e(k)=e(k)-e(k-1)
//璁剧疆浣嶇疆寮廝ID鍙傛暟
void SetPosiPidParm(PosiPidNode *pid, float kp, float ki, float kd)
{
    //闄愬埗鑼冨洿
    if(kp < 0)
    {
        kp = 0;
    }
    if(ki < 0)
    {
        ki = 0;
    }
    if(kd < 0)
    {
        kd = 0;
    }
    pid ->kp = kp;
    pid ->ki = ki;
    pid ->kd = kd;
}

//璁＄畻浣嶇疆寮廝ID杈撳嚭
//杈撳叆鍙傛暟
//expc:鏈熸湜鍊�
//curr:褰撳墠鍊�
float CalcPosiPidOut(PosiPidNode *pid, float expc, float curr)
{
    float ep=0, ei=0, ed=0;
    float posi_out=0;
    
    pid ->error_curr = expc - curr;
    pid ->sum_error += pid ->error_curr;

    ep = pid ->error_curr ;
    ei = pid ->sum_error;
    ed = pid ->error_curr - pid ->error_last;

    posi_out = pid->kp * ep + pid->ki * ei + pid->kd * ed;
    if(posi_out > pid ->limit_out_abs)
    {
        posi_out = pid ->limit_out_abs;
    }
    else if(posi_out < - pid ->limit_out_abs)
    {
        posi_out = - pid ->limit_out_abs;
    }

    pid ->error_last = pid ->error_curr;

    return posi_out;
}



/**********澧為噺寮廝ID閮ㄥ垎**********/
//螖u(k)=u(k)-u(k-1) = Kp*螖e(k)+ Ki*e(k)+ Kd*[螖e(k)-螖e(k-1)] 锛屽紡涓攅(k)=e(k)-e(k-1)

//璁剧疆澧為噺寮廝ID鍙傛暟
void SetInrcPidParm(InrcPidNode *pid, float kp, float ki, float kd)
{
    //闄愬埗鑼冨洿
    if(kp < 0)
    {
        kp = 0;
    }
    if(ki < 0)
    {
        ki = 0;
    }
    if(kd < 0)  
    {
        kd = 0;
    }
    pid ->kp = kp;
    pid ->ki = ki;
    pid ->kd = kd;
}

//璁＄畻澧為噺寮廝ID鐩爣澧為噺
//杈撳叆鍙傛暟
//expc:鏈熸湜鍊�
//curr:褰撳墠鍊�
float CalcInrcPidOut(InrcPidNode *pid, float expc, float curr)
{
    float ep=0, ei=0, ed=0;
    float inrc_out=0;
    
    pid ->error_curr = expc - curr;

    ep = pid->error_curr - pid->error_last;
    ei = pid->error_curr;
    ed = pid->error_curr - 2*pid->error_last + pid->error_pre;
    
    inrc_out = pid->kp * ep + pid->ki * ei + pid->kd * ed;
    if(inrc_out > pid ->limit_out_abs)
    {
        inrc_out = pid ->limit_out_abs;
    }
    else if(inrc_out < - pid ->limit_out_abs)
    {
        inrc_out = - pid ->limit_out_abs;
    }

    pid->error_pre = pid->error_last;
    pid->error_last = pid->error_curr;

    return inrc_out;
}



// 神经网络PID控制器结构体
// 初始化神经网络PID控制器
void init_controller(NeuralNetworkPIDController *controller,
                     double Kp_init, double Ki_init, double Kd_init, double lr) {
    if(Kp_init < 0)
    {
        Kp_init = 0;
    }
    if(Ki_init < 0)
    {
        Ki_init = 0;
    }
    if(Kd_init < 0)
    {
        Kd_init = 0;
    }
    controller->Kp = Kp_init;
    controller->Ki = Ki_init;
    controller->Kd = Kd_init;
    controller->prev_error = 0;
    controller->integral = 0;
    controller->max_output = 900;
    controller->min_output = 600;
    controller->learning_rate = lr;
}

// 神经元网络：根据误差和误差变化率计算PID参数的调整量
void updatePID(NeuralNetworkPIDController *controller, double error, double error_rate) {
    // 神经网络输入是误差和误差变化率
    double delta_Kp = controller->learning_rate * error * error_rate;      // 计算比例增益调整量
    double delta_Ki = controller->learning_rate * controller->integral * error_rate;  // 计算积分增益调整量
    double delta_Kd = controller->learning_rate * error_rate * (error - controller->prev_error);  // 计算微分增益调整量

    // 更新PID增益
    controller->Kp += delta_Kp;
    controller->Ki += delta_Ki;
    controller->Kd += delta_Kd;
}

// 计算控制信号
double compute(NeuralNetworkPIDController *controller, double setpoint, double actual) {
    double error = setpoint - actual;           // 计算误差
    double error_rate = error - controller->prev_error;  // 计算误差变化率
    controller->prev_error = error;

    // 更新PID增益
    updatePID(controller, error, error_rate);

    // 计算PID控制信号
    controller->integral += error;        // 积分项
    double derivative = error_rate;       // 微分项
    double control_signal = controller->Kp * error +
                           controller->Ki * controller->integral +
                           controller->Kd * derivative;

    // 限制输出范围
    if (control_signal > controller->max_output) control_signal = controller->max_output;
    if (control_signal < controller->min_output) control_signal = controller->min_output;

    return control_signal;
}

//int main() {
//    NeuralNetworkPIDController controller;
//    init_controller(&controller, 1.0, 0.1, 0.01, 0.01);
//
//    double setpoint = 10.0;  // 设定目标
//    double actual = 0.0;     // 当前实际输出
//
//    for (int step = 0; step < 50; ++step) {
//        double control_signal = compute(&controller, setpoint, actual);
//        actual += control_signal * 0.1;  // 假设控制器输出对系统的影响
//
//        printf("Step: %d, Control Signal: %.4f, Actual Output: %.4f\n",
//               step, control_signal, actual);
//    }
//
//    return 0;
//}






