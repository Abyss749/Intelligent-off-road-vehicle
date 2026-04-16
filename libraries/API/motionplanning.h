#ifndef __MOTIONPLANNING_H

#define __MOTIONPLANNING_H

#include "zf_common_headfile.h"
typedef struct
{
    /*模式*/
    int remotecontrol;  //控制模式
    bool Remote_DisEnable;//遥控使能标志
    int Fixed_expyaw_mode;//固定期望角度模式
    int subject_mode;  //20届科目模式，0为默认学长模式科目1.2.3.4
    int INS_DNS_Flag;//是否启动组合惯性导航
    /*人工标志位*/
    int err_gps_flag;//是启用点位纠正
    int Single_Data_write_flag;//单一的数值写入标志
    bool File_Delete_Flag;//文件清空标志位
    int uart_enable;//串口使能位
    int tft180_disable_flag;//屏幕失能标志位
    int Gyro_Getzerodrift_Flag;//获取陀螺仪零偏标志位
    int Acc_GetCalibration_Flag;//加速度计较正标志位
    int IMU_To_Forth_Flag;//IMU对北标志位
    int Full_ComPassImu_ArrayFlag;//填充罗盘 陀螺仪角度索引数组
    int ComPassImu_ArrayFilledFlag;

    int Depart_flag;//发车标志位
    int Depart_Waitting_GetStart;//发车等待获取起点
    int stop_flag;//遥控强制停止

    int Start_Get_startpoint;//表示想要获取起点
    int Getting_startpoint;//正在获取起点
    int Got_startpoint_Flag;//起点已获取

    int Point_Corret_Flag;//点修正标志位
    int position_init_flag;//位置信息初始化标志位
    int Navigation_init_flag;//导航内部函数中的一些数值的更新
    //int Position_Update_Flag;//位置更新标志位
    int Servo_Control_Mode;//IMUcontrol or Cascade_Control
    int Motor_Control_Mode;//autocontrol or manualcontrol
    int Attitude_Solution_Mode;//6轴 or 9轴
    int Beep_Level;
    /*状态预设*/
    int State_SetFlag;//状态设定标志位
    /*显示标志位*/
    int Pwm_Show_Mode;//Pwm显示模式
    int Gps_Show_Mode;//Gps显示模式
    int Imu_Show_Mode;//Imu显示模式
    int Special_Show_Mode;//特殊点显示模式
    int State_Show_Mode;//状态机显示模式
    int Pid_Show_Mode;//pid显示模式

    int Overall_Show_Mode;//总体显示模式

}Manual_Flag;
typedef struct
{
    /*与目标差距*/
    double x;  //小车x
    double y;  //小车y
    double exp_distance;
    /*角度闭环*/
    int Radius_ClosedFlag;//半径闭环标志位
    int Cal_DotYawFlag;//计算指向圆心的角度和与期望绕行角度标志位
    int Set_Dot_flag;//人工设定圆点
    double Dots_x;  //距离圆点x
    double Dots_y;  //距离圆点y
    double Dots_Radius;//实际半径
    float  Dots_SetRadius;//设定半径
    double Dots_GPSx;//圆点x
    double Dots_GPSy;//圆点y
    float expwrapyaw;//绕桶期望角度
    float Centripetal_yaw;//向心角度
    float Plasmids_rotation;//质点的旋转角度
    /*经纬度*/
    double usethisX;//真实带入使用的
    double usethisY;

    double gpsX;  //GPSx（普通）  北上下
    double gpsY;  //GPSy（普通） 北左右
    double Last_gpsX;//上一个gpsx
    double Last_gpsY;//上一个gpsy
    /*角度*/
    float fixed_yaw;//固定期望航行角
    float start_yaw;//发车的角度
    float rotation_yaw;//旋转的航向角
    float sub1_turn_angle;
    float yaw;  //小车航向
    float compassYaw;  //罗盘航向
    float imuYaw;  //IMU航向
    float imuPitch;//IMU俯仰
    float imuRoll;//IMU横滚
    /*角度融合*/
    float GPSIMUYaw_CorK;//GPS角度修正IMU角度的权重
    /*期望*/
    double expx;    //期望x
    double expy;    //期望y
    double nextexpx;  //下一个期望x
    double nextexpy;  //下一个期望y
    float expyaw;  //期望航向
    float nextexpyaw;   //下一个期望
    /*控制算法权重*/
    float Last_Servoout_Weight;//上一次舵机输出的权重

    /*误差*/
    float expyaw_error;//yaw与expyaw的差(有正负)
    float nextexpyaw_error;//yaw与nextexpyaw的差(有正负)
    float exp_nextexpyaw_error;//expyaw与nextexpyaw的差(无正负)
    float expwrapyaw_error;//yaw与expwrapyaw的差(有正负)

    /*强制控制*/
    float forced_changed_point_distance;//强制换点距离阈值
    int forced_write_count;//强制写点顺序值
    int temp_but_change;//遥控器采点变化按键
    int special_point_write_flag;//特殊点写点标志位
    int Cal_Rotation_Angle_flag;//计算旋转角度标志位
    int Cal_Rotation_yaw_flag;//计算旋转航向角标志位
    int write_lock;
    double sharp_offsetx;//回程偏移量
    double sharp_offsety;
    double s_sharp_last_offset;
    int   s_sharp_last_flag;
    float yaw__offset;//面向结果的角度偏移
    float yaw__offset_clock;//时钟周期内角度偏移量
    float imu_offset;
    u8 to_south;
    int   TURN_over;//转弯结束标志位，用来做补偿
    int   brake_distance;

    /*计数值*/
    int Write_count;//为写入的第几个点
    int Read_count;//正在读第几个写的点
    int Last_Read_count;//上一次在读哪个点
    int CompassArray_validcount;

    /*内部运行标志位*/
    bool refreshflag;  //自循迹更新是否可用
    bool trackinf;  //自循迹数据是否可用
    int Acc_Calibration_Flag;//加速度计已校准标志位
    int Interrupt_Change_Point;//特殊换点，换点与阈值无关
//    int Interrupt_DeltaAngle;//特殊换点角度差阈值
}CarStatusInf;

typedef struct
{
    /*起始点*/
    double startx;  //起点x
    double starty;  //起点y
    double Record_startx;//记录起点x
    double Record_starty;//记录起点y
    double Start_cor_x;//起点x纠正值 计算了但是没用上绝对纠正
    double Start_cor_y;//起点y纠正值 计算了但是没用上
    double endx;  //终点x
    double endy;  //终点y
    /*标志位*/
    int endflag;  //赛道读取结束
    int back;   //回程标志位
    /*赛道信息数组*/
    bool Read_Flag;
    double expect[2][20][3];  //赛道信息
    int expect_count[2][20];//用来看期望的点是第一个record的点
}TrackInf;

typedef struct
{
    /*INS*/
    double Var_INS;
    double Ins_Deltax;
    double Ins_Deltay;
    double Ins_Gpsx;
    double Ins_Gpsy;
    double Last_Ins_Gpsx;
    double Last_Ins_Gpsy;
    /*GNS*/
    double Var_GNSS;
    double delta_GpsDistance;
    double Mean_Distance;
    /*ESTIMATE*/
    double Estimate_gpsX;        //估计GPSx
    double Estimate_gpsY;        //估计GPSy
    //点位纠正
    double Err_gpsX;//总体点位纠正  这里没用上
    double Err_gpsY;
}EstmateInf;
typedef enum
{
    Leftward,
    Rightward,
    Forward,
    Backward
}WARD;
extern CarStatusInf CarStatusNode;
extern TrackInf TrackInfNode;
extern EstmateInf EstmateNode;
extern Manual_Flag Manual_Flag_Inf;
extern WARD Ward;




//函数声明
float Unify_Yaw(float yaw);
int calculate_speed(int deltaspeed);
void Unify_YawPoint(float *yawp);
void Reverse_RadiusClosed_pattern(void);
void Get_tangential_angle(void);
void Get_Dots_Distance(int mode);
float Get_ErrorYaw(float yaw_based,float yaw_Variable,WARD Yaw_Ward);
float Get_MinErrorYaw(float yaw_based,float yaw_Variable);
void UpdatePosition (void);  //更新(x,y),(fusionx,fusiony)
void ApprochAimPoint (void);  //计算自身位置和目标位置的角度
void TEST(void);
void get_expect_angle(void);
void sub1_get_expect_angle(void);
void CheckAimPoint(void);//换点
int Sharp_Judge(void);//判断是否到急转弯
int endpoint_judge(void);//判断是否到达终点
void Selective_Function(void);//选择性 函数
void Crisis_management(void);//危机处理
#endif
