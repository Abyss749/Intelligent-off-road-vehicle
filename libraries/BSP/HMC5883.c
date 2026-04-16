/**
 * @file HMC5883.c
 * @brief 电子罗盘
 * @author KurehaTian (1316497021@qq.com)
 * @date 2022-01-16
 *
 * Copyright (c) 2022 Cyber10@Cybersmartcar
 */
#include "HMC5883.h"
float ComPass_ImuArray[360];
HMC5883 HMC;
soft_iic_info_struct HMC_IIC;
float cmps_Xmin,cmps_Ymin,cmps_Zmin, cmps_Xmax,cmps_Ymax,cmps_Zmax;
int HMC5883_Init(void)
{

      DisplayCls (BLACK);
      HMC5883_SetCscale(CFS_8_1GA);
      soft_iic_init(&HMC_IIC,HMC5883_7_ADDRESS,100,HMC5833_SCL,HMC5833_SDA);
      int i = 10;

      u8 val;
    for(i = 0; i < 10000; i++);
  do
    {
        val = soft_iic_read_8bit_register(&HMC_IIC, 0x0A);
    }while(val != 0x48);
    for(i = 0; i < 10000; i++);
   do
    {
        val = soft_iic_read_8bit_register(&HMC_IIC, 0x0B);
    }while(val != 0x34);
    for(i = 0; i < 10000; i++);
    do
    {
        val = soft_iic_read_8bit_register(&HMC_IIC, 0x0C);
    }while(val !=0x33);

    //开启连续测量
    soft_iic_write_8bit_register(&HMC_IIC,HMC5833_MODE, 0x00);
    soft_iic_write_8bit_register(&HMC_IIC,HMC5833_CONFIG_B, HMC.Cscale << 5);
    return 0;
}


void HMC5883_SelfCheck(void)
{
    system_delay(1000000,1000);//1000ms
    bool startflag=1;
    DisplayStr(0,0,"Compass Self Check");
    DisplayStr(0,8,"Press Mid_key To Quit");
    cmps_Ymin = 1000;
    cmps_Xmin = 1000;
    cmps_Xmax = -1000;
    cmps_Ymax = -1000;
    while (startflag)
    {
        HMC5883_GetCompass(0);
        if(HMC.cmps_X > cmps_Xmax )
            cmps_Xmax = HMC.cmps_X;
        if(HMC.cmps_X<cmps_Xmin)
            cmps_Xmin = HMC.cmps_X;
        if(HMC.cmps_Y>cmps_Ymax)
            cmps_Ymax = HMC.cmps_Y;
        if(HMC.cmps_Y<cmps_Ymin)
            cmps_Ymin = HMC.cmps_Y;
        if (KEYMID==0)
            break;

        DisplayFloat(0,16,cmps_Xmax,5,3);
        DisplayFloat(0,24,cmps_Xmin,5,3);
        DisplayFloat(0,32,cmps_Ymax,5,3);
        DisplayFloat(0,40,cmps_Ymin,5,3);

        DisplayFloat(0,56,HMC.cmps_X,5,3);
        DisplayFloat(0,64,HMC.cmps_Y,5,3);

        DisplayFloat(0,72,HMC.cmps_Angle,5,3);

    }
}
void HMC5883_GetCompass(u8 mode)
{
    uint8 buf[6];
    float x,y;
    soft_iic_read_8bit_registers(&HMC_IIC, HMC5833_X_DATA, buf, 6);
    HMC.Raw_cmps_X = ((int16_t)buf[0] << 8) | buf[1];
    HMC.Raw_cmps_Y = ((int16_t)buf[4] << 8) | buf[5];
    HMC.Raw_cmps_Z = ((int16_t)buf[2] << 8) | buf[3];

    HMC.cmps_X = HMC.Raw_cmps_X * 0.5;
    HMC.cmps_Y = HMC.Raw_cmps_Y * 0.5;
    HMC.cmps_Z = HMC.Raw_cmps_Z * 0.5;

    if ((2*HMC.cmps_Y-cmps_Ymin-cmps_Ymax) == 0.0)
    {
        return;
    }
    else
    {
            if(!mode)
        HMC.cmps_Angle = atan2(HMC.cmps_X, HMC.cmps_Y)/3.1415926535*180.0;
            else
            {
                x = (2*HMC.cmps_X-cmps_Xmin-cmps_Xmax)/(cmps_Xmax-cmps_Xmin);
                y =(2*HMC.cmps_Y-cmps_Ymin-cmps_Ymax)/(cmps_Ymax-cmps_Ymin);
            HMC.cmps_Angle = atan2(x,y )/3.1415926535*180.0;
            }
        if (HMC.cmps_Angle < 0)
            HMC.cmps_Angle += 360;
       HMC.cmps_Angle = 360 - HMC.cmps_Angle;
    }
        HMC.cmps_Angle += 180;
        if (HMC.cmps_Angle>360)
            HMC.cmps_Angle -= 360;
}

double HMC5883_SetCscale(CFS Cscale)
{
    HMC.Cscale = Cscale;
    return 0;
}
void ComPassArrayInterpolation(void)
{
    int count;
    for(int i=0;i<360;i++)
    {
        if(ComPass_ImuArray[i]!=0)
            i++;
        else
        {
            if(i==0) count=359;
            else  count=i-1;
            while(ComPass_ImuArray[count]==0)
            {
                count--;
                if(count<0) count=360+count;
            }
            if(count>i) ComPass_ImuArray[i]=i+360-count+ComPass_ImuArray[count];
            else
                ComPass_ImuArray[i]=i-count+ComPass_ImuArray[count];
        }
    }
}
void Full_ComPassImu_Array(void)
{
    static int Full_InitFlag=0;
    if(!Full_InitFlag&&Manual_Flag_Inf.Full_ComPassImu_ArrayFlag)
    {
        Full_InitFlag=1;
        memset(ComPass_ImuArray,0,sizeof ComPass_ImuArray);
        CarStatusNode.CompassArray_validcount=0;
        Manual_Flag_Inf.ComPassImu_ArrayFilledFlag=0;
    }else if(Full_InitFlag&&Manual_Flag_Inf.Full_ComPassImu_ArrayFlag)
    {
        if(ComPass_ImuArray[Round_FloatToInt(HMC.cmps_Angle)]==0)
        {
            ComPass_ImuArray[Round_FloatToInt(HMC.cmps_Angle)]=CarStatusNode.imuYaw;
            CarStatusNode.CompassArray_validcount++;
        }
    }else if(Full_InitFlag&&!Manual_Flag_Inf.Full_ComPassImu_ArrayFlag)
    {
        Full_InitFlag=0;
        ComPassArrayInterpolation();
        Manual_Flag_Inf.ComPassImu_ArrayFilledFlag=1;
    }
}

