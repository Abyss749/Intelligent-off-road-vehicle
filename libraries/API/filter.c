/*
 * filter.c
 *
 *  Created on: 2023年4月12日
 *      Author: Oldartist
 */
#include <math.h>
#include <filter.h>

LP_2Order_Filter_Struct LP_2Order_Filter_struct;
/*返回滤波后的值
 * x:输入量
 * omega_c:截止频率
 * epsilon：阻尼比(一般为sqrt(2)/2)
 * Tsw:采样频率
 *
 */
void filter_coefficient_init(void)
{
    LP_2Order_Filter_struct.omega_c=10;
    LP_2Order_Filter_struct.epsilon=sqrt(2)/2;
    LP_2Order_Filter_struct.Tsw=0.002;

    CarStatusNode.Last_Servoout_Weight=0.7;
    //CarStatusNode.GPSIMUYaw_CorK=0.00;
    CarStatusNode.GPSIMUYaw_CorK=0.1;
}
float LP_2Order_Filter(float x, float omega_c,float epsilon,float Tsw)
{
    float b0,a0,a1,a2;
    float y;
    b0 = omega_c*omega_c * Tsw*Tsw;
    a0 = b0 + 4*epsilon*omega_c*Tsw + 4;
    a1 = 2*b0 - 8;
    a2 = b0 - 4*epsilon*omega_c*Tsw + 4;
    static float p_x[2]={0,0},p_y[2]={0,0};
    y = (b0*x + 2*b0*p_x[0] + b0*p_x[1] - a1*p_y[0] - a2*p_y[1]) / a0;
    p_x[1] = p_x[0];
    p_x[0] = x;

    p_y[1] = p_y[0];
    p_y[0] = y;
    return y;
}
/*
 * 滑动滤波
 just 一个模板 用的时候得改个函数名和宏定义名称
 *
 */

#define SmoothBuf_Length 10
float Smooth_Filter(float input)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    float FILT_TMP= 0;
    static float FILT_BUF[SmoothBuf_Length] = {0};
    for(i=SmoothBuf_Length - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = input;//新数据放最左端
    for(i=0; i<SmoothBuf_Length; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    return FILT_TMP/(float)SmoothBuf_Length;/* 滑动滤波 */
}
/*
 * 限幅滤波
 just 一个模板 用的时候得改个函数名和宏定义名称
 *
 */
float Amplitude_Limit_Filter(float input,float limit)
{
    static float Last_Output;
    float Output;
    if(Last_Output-input>=limit)
    {
        Output=Last_Output;
    }else
    {
        Output=input;
    }
    Last_Output=input;
    return Output;
}
