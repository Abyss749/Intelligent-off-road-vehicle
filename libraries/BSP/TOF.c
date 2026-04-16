/*
 * TOF.c
 *
 *  Created on: 2023年5月12日
 *      Author: Oldartist
 */
#include "TOF.h"
//从右往左 tof3 tof2 tof1
/*
 extern soft_iic_info_struct dl1a_l_iic_struct;
extern soft_iic_info_struct dl1a_m_iic_struct;
extern soft_iic_info_struct dl1a_r_iic_struct;
 */
#define DL1A_L_SCL_PIN             (P02_4)                                     // 软件 IIC SCL 引脚 连接 VL53L0X 的 SCL 引脚
#define DL1A_L_SDA_PIN             (P02_5)                                     // 软件 IIC SDA 引脚 连接 VL53L0X 的 SDA 引脚
#define DL1A_M_SCL_PIN             (P13_2)                                     // 软件 IIC SCL 引脚 连接 VL53L0X 的 SCL 引脚
#define DL1A_M_SDA_PIN             (P13_3)                                     // 软件 IIC SDA 引脚 连接 VL53L0X 的 SDA 引脚
#define DL1A_R_SCL_PIN             (P13_0)                                     // 软件 IIC SCL 引脚 连接 VL53L0X 的 SCL 引脚
#define DL1A_R_SDA_PIN             (P13_1)
void TOF_init(void)
{
    dl1a_init (&dl1a_l_iic_struct,DL1A_L_SCL_PIN, DL1A_L_SDA_PIN);
    dl1a_init (&dl1a_m_iic_struct,DL1A_M_SCL_PIN, DL1A_M_SDA_PIN);
    dl1a_init (&dl1a_r_iic_struct,DL1A_R_SCL_PIN, DL1A_R_SDA_PIN);
}
void TOF_Getdistance(void)
{
    dl1a_get_distance (&dl1a_l_iic_struct,&dl1a_l_distance_mm,0);
    dl1a_get_distance (&dl1a_m_iic_struct,&dl1a_m_distance_mm,1);
    dl1a_get_distance (&dl1a_r_iic_struct,&dl1a_r_distance_mm,2);
}


