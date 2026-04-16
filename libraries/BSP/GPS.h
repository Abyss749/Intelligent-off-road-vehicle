/*
 *  H File Name : GPS.h
 *  Author : Young && Aoiiix
 *  File Brief : GPS解包
 *  Date : 2022/1/15
 *  Copyright @2022年 赛博智能车实验室. All rights reserved.
 */
#ifndef __GPS_H
#define __GPS_H
#include "zf_common_headfile.h"


#define GPSTX            UART3_TX_P15_6//UART1_TX_P11_12
#define GPSRX            UART3_RX_P15_7//UART1_RX_P11_10
#define GPSUART          UART_3//UART_1
#define GPSBound         115200
#define PI              3.1415926535898
#define Angle2Rad(X)    (X * PI / 180.0)//角度转换为弧度
#define Rad2Angle(X)    (X * 180.0 / PI)//弧度转换为角度

//结构体定义
typedef struct
{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
	  int ms; 
} DATE_TIME;

typedef struct
{
    int latitudeint;      //纬度
	  int latitudefloat;
    int longitudeint;     //经度
	  int longitudefloat;
    double latitude_Degree;  //纬度,度
    double longitude_Degree; //经度,度
	  double latitude_DegreeStart;
	  double longitude_DegreeStart; //经度,度
	  double delta_latitude;  //纬度变换量
	  double delta_longitude;  //经度变化量
    float speed;          //地面速率
    float direction;      //地面航向
    int satellite;
	  bool informationflag;  //是否有新数据需要处理
	  int setorgdata;  //是否将当前点设置为起点
    u8 NS;
    u8 EW;
    DATE_TIME Time;
} GPS_INFO;

//声明外部变量

extern GPS_INFO GPSInfNode;

extern const double EARTH_RADIUS;//地球半径(单位：m)

//函数声明

void GPS_Data_Function(void);//gps解析后的数据的操作

void Get_start_point(void);//获取起点

void Gps_GetAverage(void);

void Get_Dot_ManualPoint(void);

void Gps_Estimate_Update(void);

double get_angle(double L, double r) ;//根据弧长和半径求角度

double GetDistant(double latitude1, double longitude1, double latitude2, double longitude2); //计算两点距离

#endif
