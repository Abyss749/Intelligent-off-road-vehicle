/*
 * Auto_RecordPoint.h
 *
 *  Created on: 2023年6月29日
 *      Author: Oldartist
 */

#ifndef LIBRARIES_API_AUTO_RECORDPOINT_H_
#define LIBRARIES_API_AUTO_RECORDPOINT_H_
#include "zf_common_headfile.h"
typedef enum
{
    East,//东
    South,//南
    West,//西
    North,//北
    Random_Direciton//非特殊朝向
}DIRECTION;
typedef struct
{
    DIRECTION direction;
    int    DirectionInt;
    double Record_GPSx;
    double Record_GPSy;

    double degree_right;//右边道
    double degree_Barrel;//锥桶行没用上
    double degree_left;//左边道
    double degree_mid;//锥桶判别靠近坡道的那一行
    double Start_degree;
    double Sharp_degree;

}RecordInf;//只打特殊点，其余自动生成点
extern RecordInf RecordNode;
extern int startinit_flag;
void Record_SpecialPoint(void);
void Auto_Degree_Create();//已踩完特殊点
void Sub1_Auto_Record_Create(void);//科目一自动生成轨迹
void Sub2_Auto_Record_Create(void);//科目二专属点生成法
void Sub2_2Auto_Record_Create(void);
void Sub3_Auto_Record_Create(void);//科目三专属点生成法
void Auto_Record_Create(void);//默认生成轨迹
void Auto_Create(void);//总体生成
//Record_GPSx
//DirectionInt=
#endif /* LIBRARIES_API_AUTO_RECORDPOINT_H_ */
