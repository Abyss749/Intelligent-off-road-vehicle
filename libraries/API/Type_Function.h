/*
 * Type_Function.h
 *
 *  Created on: 2023Äê6ÔÂ2ÈÕ
 *      Author: 13687
 */

#ifndef LIBRARIES_API_TYPE_FUNCTION_H_
#define LIBRARIES_API_TYPE_FUNCTION_H_
#include "zf_common_headfile.h"
void Get_Comma(const char *data,unsigned char index[]);
int u8_to_int(unsigned char char_num);
double string_to_double(const char *data,u8 index[],int num);
void double_to_string(double num, char *str,int integer_num, int precision) ;
void float_to_string(float num, char *str,int integer_num, int precision);
void FindComma(u8 *buf, char *line);
float GetNumber(char *buf, u8 *index, u8 n);




#endif /* LIBRARIES_API_TYPE_FUNCTION_H_ */
