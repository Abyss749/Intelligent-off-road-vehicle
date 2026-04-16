/*
 * delay.h
 *
 *  Created on: 2023Äê6ÔÂ1ÈÕ
 *      Author: 13687
 */

#ifndef LIBRARIES_API_DELAY_H_
#define LIBRARIES_API_DELAY_H_
#include "zf_common_headfile.h"
typedef struct
{
    int Delay_cc60_ch0_Enable;
    int Delay_cc60_ch0_Times;

    int Delay_cc60_ch1_Enable;
    int Delay_cc60_ch1_Times;

    int Delay_cc61_ch0_Enable;
    int Delay_cc61_ch0_Times;

    int Delay_cc61_ch1_Enable;
    int Delay_cc61_ch1_Times;

}Delay_Enable;
extern Delay_Enable Delay_enable;
int NonStop_Delay_cc60_ch0(int times);
int NonStop_Delay_cc60_ch1(int times);
int NonStop_Delay_cc61_ch0(int times);
int NonStop_Delay_cc61_ch1(int times);
#endif /* LIBRARIES_API_DELAY_H_ */
