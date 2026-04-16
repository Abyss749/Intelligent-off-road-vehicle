/*
 * Beep.c
 *
 *  Created on: 2023Äê7ÔÂ18ÈÕ
 *      Author:
 */
#include "Beep.h"
void Beep_Init()
{
    gpio_init(P33_11,GPO,1,GPO_PUSH_PULL);
}
void Beep_Set(uint8 level)
{
    gpio_set_level(P33_11,level);
}



