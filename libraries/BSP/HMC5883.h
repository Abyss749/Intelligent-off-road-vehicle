/**
 * @file HMC5883.h
 * @brief 电子罗盘
 * @author KurehaTian (1316497021@qq.com)
 * @date 2022-01-16
 * 
 * Copyright (c) 2022 Cyber10@Cybersmartcar
 */
#ifndef _HMC5883_H_
#define _HMC5883_H_
#include "zf_common_headfile.h"

#define HMC5883_7_ADDRESS 0x1E
#define HMC5883_ADDRESS_READ 0x3D
#define HMC5883_ADDRESS_WRITE 0x3C

#define HMC5833_CONFIG_A 0x00
#define HMC5833_CONFIG_B 0x01
#define HMC5833_MODE    0x02
#define HMC5833_X_DATA 0x03
#define HMC5833_STATUS 0x09

#define HMC5833_SCL P21_7
#define HMC5833_SDA P20_0

typedef enum
{
    CFS_0_88GA = 0,
    CFS_1_3GA,
    CFS_1_9GA,
    CFS_2_5GA,
    CFS_4_0GA,
    CFS_4_7GA,
    CFS_5_6GA,
    CFS_8_1GA,
} CFS;


//实际上这个只需要看一个相对大小关系，
//化成比例即可，没必要计算出具体数值

typedef struct
{
    //原始罗盘数据
    int16 Raw_cmps_X, Raw_cmps_Y, Raw_cmps_Z;

    //实际罗盘数据
    float cmps_X, cmps_Y, cmps_Z;

    //三方向单位向量
    float cmps_i,cmps_j,cmps_k;

    //模式
    CFS Cscale;
    
    float cmps_modulus;    //三向量的模
    float cmps_Angle,cmps_dAngle;  //磁偏角
    float correction_value;

} HMC5883;
extern HMC5883 HMC;
extern soft_iic_info_struct HMC_IIC;
extern float cmps_Xmin,cmps_Ymin,cmps_Zmin, cmps_Xmax,cmps_Ymax,cmps_Zmax;
extern float ComPass_ImuArray[360];
double HMC5883_SetCscale(CFS Cscale);
int HMC5883_Init(void);
void HMC5883_GetCompass(u8 mode);
void HMC5883_SelfCheck(void);
void Full_ComPassImu_Array(void);

#endif
