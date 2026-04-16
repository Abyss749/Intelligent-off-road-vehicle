/*
 * filter.h
 *
 *  Created on: 2023Äê4ÔÂ12ÈÕ
 *      Author: 13687
 */

#ifndef LIBRARIES_API_FILTER_H_
#define LIBRARIES_API_FILTER_H_
#include "zf_common_headfile.h"

typedef struct
{
    float omega_c;
    float epsilon;
    float Tsw;
}LP_2Order_Filter_Struct;
void filter_coefficient_init(void);
float LP_2Order_Filter(float x, float omega_c,float epsilon,float Tsw);

extern LP_2Order_Filter_Struct LP_2Order_Filter_struct;

#endif /* LIBRARIES_API_FILTER_H_ */
