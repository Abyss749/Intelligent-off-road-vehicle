/*********************************************************************************************************************
 * COPYRIGHT NOTICE
 *中国计量大学.赛博智能车实验室
 * All rights reserved.
 * @file            display.h
 * @author          Xiangyu Li
 * @Software        ADS v1.2.2
 * @Target core     TC364DP
 * @date            2021-1-1
 ********************************************************************************************************************/
#ifndef display_h
#define display_h
#include "zf_common_headfile.h"
#define row(x) ((x)*8)

/*结构体的定义*/
//菜单显示状态
typedef enum
{
  PAGE_1,
  PAGE_2,
  PAGE_3,
  PAGE_4,
  PAGE_5,
  PAGE_6,
  PAGE_7,
  PAGE_8,
  PAGE_9,
  PAGE_10,
  PAGE_11,
  PAGE_12,
  PAGE_13,
  PAGE_14,
  PAGE_15,
  PAGE_16,
}MenuStatusNode;

//行显示状态
typedef enum
{
  LINE1 = 0,
  LINE2,
  LINE3,
  LINE4,
  LINE5,
  LINE6,
  LINE7,
  LINE8,
  LINE9,
  LINE10,
  LINE11,
  LINE12,
  LINE13,
  LINE14,
  LINE15,
  LINE16,
}LineStatusNode;

//显示界面配置结构体
typedef struct
{
  MenuStatusNode DataMenuValue;//菜单页数
  LineStatusNode LineValue;//当前行数
}DataShowVarCfgNode;


/*函数的声明*/
extern DataShowVarCfgNode DataShowVar;
void SwitchFunction(void);
void AppDataShowInit(void);
void AppDataShowFunction(void);//用户界面(OLED)


#endif


