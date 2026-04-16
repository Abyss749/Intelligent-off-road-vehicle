/*
 * Kalman.h
 *
 *  Created on: 2023年7月10日
 *      Author: 13687
 */

#ifndef LIBRARIES_API_KALMAN_H_
#define LIBRARIES_API_KALMAN_H_
#include "zf_common_headfile.h"
typedef struct {
    float x;        // state
    float A;        // x(n)=A*x(n-1)+u(n),u(n)~N(0,q)
    float H;        // z(n)=H*x(n)+w(n),w(n)~N(0,r)
    float q;        // process(predict) noise convariance预测噪声方差
    float r;        // measure noise(error) convariance测量噪声方差
    float p;        // estimated error convariance 估计误差方差
    float gain;     // kalman gain 卡尔曼增益
} kalman1_filter_t;





#endif /* LIBRARIES_API_KALMAN_H_ */
