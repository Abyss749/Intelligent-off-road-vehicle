/*
 * Flash_Data_Function.h
 *
 *  Created on: 2023年6月30日
 *      Author: oldartist
 */

#ifndef LIBRARIES_API_FLASH_DATA_FUNCTION_H_
#define LIBRARIES_API_FLASH_DATA_FUNCTION_H_
#include "zf_common_headfile.h"
#define Flash_Data_Num 44
typedef struct
{
  char*  label;
  void*  data;
  u8     intlenth;
  u8     floatlenth;
  u8     floatflag;
}FlashDateInf;
void DataOperate (void);  //数据操作
void Special_Point_Function(int mode);
void Single_DoubleData_Write(double data,int intlenth,int floatlenth);
void Single_FloatData_Write(float data);
void Parameters_FlashInit(void);
void Parameters_FlashWrite(void);
void Parameters_FlashRead(void);

#endif /* LIBRARIES_API_FLASH_DATA_FUNCTION_H_ */
