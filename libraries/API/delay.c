/*
 * delay.c
 *
 *  Created on: 2023Äê6ÔÂ1ÈÕ
 *      Author: 13687
 */
#include"delay.h"
Delay_Enable Delay_enable;

int NonStop_Delay_cc60_ch0(int times)
{
    static int count=0;
    if(count<times)
    {
        count++;
        if(count==times)
        {
            count=0;
            return 1;
        }
    }
    return 0;
}
int NonStop_Delay_cc60_ch1(int times)
{
    static int count=0;
    if(count<times)
    {
        count++;
        if(count==times)
        {
            count=0;
            return 1;
        }
    }
    return 0;
}
int NonStop_Delay_cc61_ch0(int times)
{
    static int count=0;
    if(count<times)
    {
        count++;
        if(count==times)
        {
            count=0;
            return 1;
        }
    }
    return 0;
}
int NonStop_Delay_cc61_ch1(int times)
{
    static int count=0;
    if(count<times)
    {
        count++;
        if(count==times)
        {
            count=0;
            return 1;
        }
    }
    return 0;
}



