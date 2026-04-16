/*
 *  C File Name : GPS.c
 *  Author : Aoiiix && Young
 *  File Brief : GPS解包
 *  Date : 2022/1/15
 *  Copyright @2022年 赛博智能车实验室. All rights reserved.
 */
#include "GPS.h"
/*
 *  声明相关结构体与变量
 */
GPS_INFO GPSInfNode;
const double EARTH_RADIUS = 6378137;//地球半径(单位：m)
void Get_start_point(void)
{
    if(Manual_Flag_Inf.Getting_startpoint)
    {
        static int count=0;
        static double Sum_GPS_X=0,Sum_GPS_Y=0;
        if(count<50)
        {
            Sum_GPS_X+=CarStatusNode.gpsX;
            Sum_GPS_Y+=CarStatusNode.gpsY;
            count++;
        }
        if(count==50)
        {
            TrackInfNode.startx= Sum_GPS_X/50;
            TrackInfNode.starty= Sum_GPS_Y/50;
            if(Manual_Flag_Inf.Point_Corret_Flag)
            {
                TrackInfNode.Start_cor_x=TrackInfNode.Record_startx-TrackInfNode.startx;//计算了但是没用上
                TrackInfNode.Start_cor_y=TrackInfNode.Record_starty-TrackInfNode.starty;//计算了但是没用上
                EstmateNode.Estimate_gpsX=TrackInfNode.Record_startx;
                EstmateNode.Estimate_gpsY=TrackInfNode.Record_starty;
            }else
            {
                EstmateNode.Estimate_gpsX=TrackInfNode.startx;
                EstmateNode.Estimate_gpsY=TrackInfNode.starty;
            }
            Manual_Flag_Inf.Getting_startpoint=0;
            Manual_Flag_Inf.Got_startpoint_Flag=1;
            count=0;
            Sum_GPS_X=0;
            Sum_GPS_Y=0;
        }
    }
}
#define Average_num 50
void Get_Dot_ManualPoint(void)//手动采点
{
    static int count=0;
    static double Sum_GPS_X=0,Sum_GPS_Y=0;
    if(count<Average_num)
    {
        Sum_GPS_X+=CarStatusNode.gpsX;
        Sum_GPS_Y+=CarStatusNode.gpsY;
        count++;
    }
    if(count==Average_num)
    {
        CarStatusNode.Dots_GPSx=Sum_GPS_X/Average_num;
        CarStatusNode.Dots_GPSy=Sum_GPS_Y/Average_num;
        CarStatusNode.Set_Dot_flag=0;
        count=0;
        Sum_GPS_X=0;
        Sum_GPS_Y=0;
    }
}


double get_angle(double L, double r)
{
    double radian = L / r;  // 计算弧度
    double degree = Rad2Angle(radian) ;  // 弧度转换为度数
    return degree;
}

double GetDistant (double latitude1, double longitude1, double latitude2, double longitude2)
{
    double rad_latitude1;
    double rad_latitude2;
    double rad_longitude1;
    double rad_longitude2;
    double distance;
    double a;
    double b;

    rad_latitude1 = Angle2Rad(latitude1);//根据角度计算弧度
    rad_latitude2 = Angle2Rad(latitude2);
    rad_longitude1 = Angle2Rad(longitude1);
    rad_longitude2 = Angle2Rad(longitude2);

    a = rad_latitude1 - rad_latitude2;
    b = rad_longitude1 - rad_longitude2;

    distance = 2 * asin(sqrt(pow(sin(a/2),2) + cos(rad_latitude1)*cos(rad_latitude2)*pow(sin(b/2),2)));
    distance = distance * EARTH_RADIUS;
    if (latitude1 < latitude2)
		return -1*distance;
	if (longitude1<longitude2)
	    return -1*distance;
    return distance;
}

double get_two_points_azimuth(double latitude1, double longitude1, double latitude2, double longitude2)
{
    latitude1 = Angle2Rad(latitude1);
    latitude2 = Angle2Rad(latitude2);
    longitude1 = Angle2Rad(longitude1);
    longitude2 = Angle2Rad(longitude2);

    double x = sin(longitude2 - longitude1) * cos(latitude2);
    double y = cos(latitude1) * sin(latitude2) - sin(latitude1) * cos(latitude2) * cos(longitude2 - longitude1);
    double angle = Rad2Angle(atan2(x,y));
    return angle>0?angle:angle+360;
}
#define GpsYawSmoothBuf_Length 10
float GpsYawSmooth_Filter(float input)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    float FILT_TMP= 0;
    static float FILT_BUF[GpsYawSmoothBuf_Length] = {0};
    for(i=GpsYawSmoothBuf_Length - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = input;//新数据放最左端
    for(i=0; i<GpsYawSmoothBuf_Length; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    return FILT_TMP/(float)GpsYawSmoothBuf_Length;/* 滑动滤波 */
}

void GpsImu_YawCor(void)
{
    if(abs(EncoderData.Encoder)>10)
    {
        GPSInfNode.direction=GpsYawSmooth_Filter(GPSInfNode.direction);
        float yaw_error=Get_MinErrorYaw(GPSInfNode.direction,CarStatusNode.imuYaw);
        if(fabs(yaw_error)<10)
        {
            CarStatusNode.imuYaw+=CarStatusNode.GPSIMUYaw_CorK*yaw_error;
            Unify_YawPoint(&CarStatusNode.imuYaw);
            Quaternion_update(360-CarStatusNode.imuYaw,CarStatusNode.imuPitch,CarStatusNode.imuRoll);
        }
    }
}
void GPS_StartPoint_Cor(void)//内部调用函数 普通gps函数更新
{
    CarStatusNode.Last_gpsX = CarStatusNode.gpsX;
    CarStatusNode.Last_gpsY = CarStatusNode.gpsY;
    if(Manual_Flag_Inf.Point_Corret_Flag)
    {
        if(_abs(TrackInfNode.Record_startx-TrackInfNode.startx)>0&&_abs(TrackInfNode.Record_startx-TrackInfNode.startx)<1)
            CarStatusNode.gpsX = GPSInfNode.latitude_Degree+TrackInfNode.Record_startx-TrackInfNode.startx;
        else
            CarStatusNode.gpsX = GPSInfNode.latitude_Degree;

        if(_abs(TrackInfNode.Record_starty-TrackInfNode.starty)>0&&_abs(TrackInfNode.Record_starty-TrackInfNode.starty)<1)
        {
            CarStatusNode.gpsY = GPSInfNode.longitude_Degree+TrackInfNode.Record_starty-TrackInfNode.starty;
        }else
        {
            CarStatusNode.gpsY = GPSInfNode.longitude_Degree;
        }
    }else
    {
        CarStatusNode.gpsX = GPSInfNode.latitude_Degree;
        CarStatusNode.gpsY = GPSInfNode.longitude_Degree;
    }
}
#define DistanceSmoothBuf_Length 10
float DistanceSmooth_Filter(float input)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    double FILT_TMP= 0;
    static double FILT_BUF[DistanceSmoothBuf_Length] = {0};
    for(i=DistanceSmoothBuf_Length - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = input;//新数据放最左端
    for(i=0; i<DistanceSmoothBuf_Length; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    return FILT_TMP/(double)DistanceSmoothBuf_Length;/* 滑动滤波 */
}
void Gps_Estimate_Update(void) // GPS估计更新函数 惯导组合参数更新 内部调用
{
    // 如果手动位置更新标志被设置（注释掉了，可能是调试用的）
    // if (Manual_Flag_Inf.Position_Update_Flag)
    {
        // 保存上一次的GPS X坐标估计值
        EstmateNode.Last_Ins_Gpsx = EstmateNode.Estimate_gpsX;
        // 保存上一次的GPS Y坐标估计值
        EstmateNode.Last_Ins_Gpsy = EstmateNode.Estimate_gpsY;
        // 将GPS X坐标的增量重置为0
        EstmateNode.Ins_Deltax = 0;
        // 将GPS Y坐标的增量重置为0
        EstmateNode.Ins_Deltay = 0;
        // 清除手动位置更新标志
        //Manual_Flag_Inf.Position_Update_Flag = 0;
    }
}

void Update_Expdistant(void)//应该是用不上的，因为没有绕圆桶
{
    double xdistant=0,ydistant=0;
    if (CarStatusNode.expx*CarStatusNode.expy!=0)
    {
        xdistant = GetDistant(CarStatusNode.gpsX,CarStatusNode.gpsY,CarStatusNode.expx,CarStatusNode.gpsY);
        ydistant = GetDistant(CarStatusNode.gpsX,CarStatusNode.gpsY,CarStatusNode.gpsX,CarStatusNode.expy);
    }
    if (fabs(xdistant)<100&&fabs(ydistant)<100)
    {
        CarStatusNode.x = -1*xdistant;
        CarStatusNode.y = -1*ydistant;
    }
    double Dots_xdistant=0,Dots_ydistant=0;
    if (CarStatusNode.Dots_GPSx*CarStatusNode.Dots_GPSy!=0)
    {
        Dots_xdistant = GetDistant(CarStatusNode.gpsX,CarStatusNode.gpsY,CarStatusNode.Dots_GPSx,CarStatusNode.gpsY);
        Dots_ydistant = GetDistant(CarStatusNode.gpsX,CarStatusNode.gpsY,CarStatusNode.gpsX,CarStatusNode.Dots_GPSy);
    }
    if (fabs(Dots_xdistant)<100&&fabs(Dots_ydistant)<100)
    {
        CarStatusNode.Dots_x = -1*Dots_xdistant;
        CarStatusNode.Dots_y = -1*Dots_ydistant;
    }

}//滤波
#define SmoothBuf_Length_GPSX 10
float Smooth_Filter_GPSX(float input)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    float FILT_TMP= 0;
    static float FILT_BUF[SmoothBuf_Length_GPSX] = {0};
    for(i=SmoothBuf_Length_GPSX - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = input;//新数据放最左端
    for(i=0; i<SmoothBuf_Length_GPSX; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    return FILT_TMP/(float)SmoothBuf_Length_GPSX;/* 滑动滤波 */
}
#define SmoothBuf_Length_GPSY 10
float Smooth_Filter_GPSY(float input)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    float FILT_TMP= 0;
    static float FILT_BUF[SmoothBuf_Length_GPSY] = {0};
    for(i=SmoothBuf_Length_GPSY - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = input;//新数据放最左端
    for(i=0; i<SmoothBuf_Length_GPSY; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    return FILT_TMP/(float)SmoothBuf_Length_GPSY;/* 滑动滤波 */
}
#define SmoothBuf_Length_GPSD 10
float Smooth_Filter_GPSD(float input)
{
    u8 i;
    /* 平滑滤波数组参数定义 */
    float FILT_TMP= 0;
    static float FILT_BUF[SmoothBuf_Length_GPSD] = {0};
    for(i=SmoothBuf_Length_GPSD - 1;i>=1;i--)
    {
        FILT_BUF[i] = FILT_BUF[i-1];//右移
    }
        FILT_BUF[0] = input;//新数据放最左端
    for(i=0; i<SmoothBuf_Length_GPSD; i++)
    {
        FILT_TMP += FILT_BUF[i];//把十个加起来
    }
    return FILT_TMP/(float)SmoothBuf_Length_GPSD;/* 滑动滤波 */
}

void GPS_Data_Function(void)
{
///if（state=转弯）{var+gps}
    //else正常
    static double all_offset_x,all_offset_y,s_shape_off;
    s_shape_off=CarStatusNode.s_sharp_last_offset;
    if(RecordNode.direction==South)s_shape_off=-CarStatusNode.s_sharp_last_offset;
    if(Road_state==SHARP_TURN){all_offset_x = (CarStatusNode.sharp_offsetx/1000000);};//东+西-
    if(CarStatusNode.TURN_over==1||CarStatusNode.s_sharp_last_flag==1)//相当于是一个修改位，改完后状态不变
       {CarStatusNode.s_sharp_last_flag=0;//临界判断非常关键
        all_offset_y = (CarStatusNode.sharp_offsety/1000000) + (s_shape_off/1000000);
       }
//        if(CarStatusNode.TURN_over==1)
//    {all_offset_y = (CarStatusNode.sharp_offsety/1000000);}
    GPSInfNode.latitude_Degree=Smooth_Filter_GPSX(gps_tau1201.latitude);//+var  初始化0注意xy，注意小数点后六位，注意加和减
    GPSInfNode.longitude_Degree=Smooth_Filter_GPSY(gps_tau1201.longitude);

    GPSInfNode.direction=Smooth_Filter_GPSD(gps_tau1201.direction);
    //gps修正imu的角度(gps更新修正)
    GpsImu_YawCor();
    //gps最新更新点的修正
    GPS_StartPoint_Cor();

    CarStatusNode.gpsX-=all_offset_x;
    CarStatusNode.gpsY-=all_offset_y;

    //估计点  这里全被注释
    if(!EncoderData.Encoder)
        EstmateNode.delta_GpsDistance=0;
    else
    EstmateNode.delta_GpsDistance=abs(GetDistant(CarStatusNode.Last_gpsX,CarStatusNode.Last_gpsY,CarStatusNode.gpsX,CarStatusNode.gpsY)/(double)EncoderData.Encoder);
    EstmateNode.Mean_Distance=DistanceSmooth_Filter(EstmateNode.delta_GpsDistance);
    EstmateNode.Var_GNSS=abs((EstmateNode.delta_GpsDistance-EstmateNode.Mean_Distance)/EstmateNode.Mean_Distance);

    if(EstmateNode.Var_GNSS>=1) EstmateNode.Var_GNSS=1;
    EstmateNode.Estimate_gpsX=EstmateNode.Var_GNSS*EstmateNode.Ins_Gpsx+(1-EstmateNode.Var_GNSS)*CarStatusNode.gpsX;
    EstmateNode.Estimate_gpsY=EstmateNode.Var_GNSS*EstmateNode.Ins_Gpsy+(1-EstmateNode.Var_GNSS)*CarStatusNode.gpsY;
//    估计点更新
    Gps_Estimate_Update();//注释部分
    //采集特殊点
    Record_SpecialPoint();
    Get_start_point();
    //更新与下一个点的距离
    Update_Expdistant();
    //注意注意！！因为屏幕资源被大量使用
    if(Manual_Flag_Inf.INS_DNS_Flag){
        if(!EncoderData.Encoder){
            CarStatusNode.usethisX=EstmateNode.Estimate_gpsX;//CarStatusNode.gpsX是我们最终使用的值
            CarStatusNode.usethisY=EstmateNode.Estimate_gpsY;
        }
    }else
    {       CarStatusNode.usethisX=CarStatusNode.gpsX;
            CarStatusNode.usethisY=CarStatusNode.gpsY;
    }

}
