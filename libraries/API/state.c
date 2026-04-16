/*
 * state.c
 *
 *  Created on: 2023年3月30日
 *      Author: Oldartist
 */
#include<state.h>
int Get_Dots_Distance_Mode=1;
StateSet_STRUCT StateSet;
ROAD_STATE Road_state;
BASIC_DATA Basic[state_length];
void state_init(void)
{
    Basic[PREPARE_START].expect_speed=0;
    //直道
    Basic[STRAIGHT_ROAD].Change_Point_Distance=3;
    Basic[STRAIGHT_ROAD].expect_speed=1600;//7000
    //坡道
    Basic[PRE_HILL].Reduction_Count=1;
    Basic[PRE_HILL].expect_speed=1500;//6000
    Basic[PRE_HILL].Change_Point_Distance=3;

    Basic[HILL].expect_speed=1200;//5000
    Basic[HILL].Change_Point_Distance=3;
    Basic[HILL].Hill_JudgeRoll=0;//10
    //颠簸路段
    Basic[PRE_BUMPY_ROAD].Reduction_Count=1;
    Basic[PRE_BUMPY_ROAD].expect_speed=1500;//6000
    Basic[PRE_BUMPY_ROAD].Change_Point_Distance=3;

    Basic[BUMPY_ROAD].expect_speed=1500;//5000
    Basic[BUMPY_ROAD].Change_Point_Distance=3;
    Basic[BUMPY_ROAD].Hill_JudgeRoll=0;//10
    //桥洞
    Basic[PRE_BRIDGE].Reduction_Count=1;
    Basic[PRE_BRIDGE].expect_speed=900;//6000
    Basic[PRE_BRIDGE].Change_Point_Distance=3;

    Basic[BRIDGE].expect_speed=1200;//5000
    Basic[BRIDGE].Change_Point_Distance=2;
    Basic[BRIDGE].Hill_JudgeRoll=0;//10
    //草地
    Basic[PRE_LAWN].Reduction_Count=1;
    Basic[PRE_LAWN].expect_speed=1500;//6000
    Basic[PRE_LAWN].Change_Point_Distance=3;

    Basic[LAWN].expect_speed=1500;//5000
    Basic[LAWN].Change_Point_Distance=3;
    Basic[LAWN].Hill_JudgeRoll=0;//10
    //急转弯
    Basic[PRE_SHARP].Reduction_Count=2;
    Basic[PRE_SHARP].expect_speed=1500;//6000
    Basic[PRE_SHARP].Change_Point_Distance=2;

    Basic[SHARP_TURN].Change_Point_Distance=2;
    Basic[SHARP_TURN].expect_speed=1400;//5500
    //绕桶
    Basic[PRE_WRAPPING].Reduction_Count=1;
    Basic[PRE_WRAPPING].expect_speed=900;//4500
    Basic[PRE_WRAPPING].Change_Point_Distance=1.3;

    Basic[WRAPPING_BARREL].expect_speed=1200;//4000
    Basic[WRAPPING_BARREL].SetRadius=1;
    //s弯道
    Basic[PRE_S_SHAPE].Reduction_Count=1;//2
    Basic[PRE_S_SHAPE].expect_speed=1300;//4000
    Basic[PRE_S_SHAPE].Change_Point_Distance=1.2;

    Basic[S_SHAPE_ROAD].expect_speed=1500;//3500
    Basic[S_SHAPE_ROAD].Change_Point_Distance=1.5;//1.5;
    Basic[S_SHAPE_ROAD].Judge_GapYaw=30;//30

    //新增元素
    CarStatusNode.TURN_over=0;
    CarStatusNode.s_sharp_last_flag=0;
    CarStatusNode.s_sharp_last_offset = 0;
    CarStatusNode.brake_distance = 1;
    CarStatusNode.imu_offset=-0.12;
    //CarStatusNode.brake_distance
    CarStatusNode.to_south=0;
}
void state(void){
   switch(Manual_Flag_Inf.subject_mode){
       case 1://科目一
           Sub1_state_function();break;
       case 2://科目一
           Sub2_state_function();break;
       default ://
           state_function();break;
           }
}
void Sub1_state_function(void){
       static int Element_count=0;
       //准备区域
       if(Manual_Flag_Inf.Depart_flag&&Element_count==0){IMU_Get_ZeroDrift();}//自动获取0偏//加速度计校准
       //正式状态机
       switch(Road_state)//Road_state为全局变量
       {
           case PREPARE_START:
               if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PREPARE_START].expect_speed;
               if(Manual_Flag_Inf.Depart_flag)//发车标志位
               {
                   Manual_Flag_Inf.Depart_flag=0;
                   CarStatusNode.start_yaw=CarStatusNode.yaw;
                   if(!Manual_Flag_Inf.Depart_Waitting_GetStart)
                   {
                       if(!Manual_Flag_Inf.Point_Corret_Flag)//不做起点修正直接发车
                       {
                           Element_count=0;
                           Road_state=STRAIGHT_ROAD;
                           //Manual_Flag_Inf.tft180_disable_flag=1;//1
                           PwmInfNode.MotoDir  = 1;//0
                           break;
                       }else//开始获取起点
                       {
                           Manual_Flag_Inf.Start_Get_startpoint=1;
                           Manual_Flag_Inf.Depart_Waitting_GetStart=1;
                       }
                   }
               }
               if(Manual_Flag_Inf.Depart_Waitting_GetStart&&Manual_Flag_Inf.Got_startpoint_Flag)//起点修正的发车
               {
                       Element_count=0;
                       Road_state=STRAIGHT_ROAD;
                       //Manual_Flag_Inf.tft180_disable_flag=0;//1
                       PwmInfNode.MotoDir = 1;//0
                       Manual_Flag_Inf.Got_startpoint_Flag = 0;
                       Manual_Flag_Inf.Depart_Waitting_GetStart = 0;
                       break;
               }
               break;
           case STRAIGHT_ROAD:
               CarStatusNode.forced_changed_point_distance=Basic[STRAIGHT_ROAD].Change_Point_Distance;
               if(!Manual_Flag_Inf.Motor_Control_Mode){if(PwmInfNode.MotoDuty==0)PwmInfNode.MotoDuty=1000;
                                                       else if(PwmInfNode.MotoDuty<Basic[STRAIGHT_ROAD].expect_speed)PwmInfNode.MotoDuty+=50;
                                                       else PwmInfNode.MotoDuty=Basic[STRAIGHT_ROAD].expect_speed;}
               switch(StateSet.Status_Order[Element_count])
               {
                   case SHARP_NUM:
                       if(CarStatusNode.Read_count>=StateSet.sharp_data.Sharp_Count-Basic[PRE_SHARP].Reduction_Count)
                       {
                           Road_state=PRE_SHARP;
                       }
                       break;
                   default:
                       break;
               }
               break;
           case PRE_SHARP:

               CarStatusNode.forced_changed_point_distance=Basic[PRE_SHARP].Change_Point_Distance;
               if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_SHARP].expect_speed;
               if(Sharp_Judge())
               {
                   Road_state=SHARP_TURN;
               }
               break;
           case SHARP_TURN:
               //CarStatusNode.Radius_ClosedFlag=1;//试试看半径闭环的效果是不是更好
               if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[SHARP_TURN].expect_speed;
               CarStatusNode.forced_changed_point_distance=Basic[SHARP_TURN].Change_Point_Distance;
               if(fabs(Get_MinErrorYaw(CarStatusNode.yaw,Unify_Yaw(CarStatusNode.start_yaw-180)))<8 &&//右8
                       fabs(Get_MinErrorYaw(CarStatusNode.yaw,Unify_Yaw(CarStatusNode.start_yaw-180)))>-2  )//掉头角度小于10
               {//先出弯再判断是否进直到
                   if(!Element_Toggle(Element_count))//这里会直接去PRE_END
                       Road_state=PRE_END;
//                   TrackInfNode.endflag=1;
//                   Road_state=PRE_END;
//                   PwmInfNode.MotoDuty = 1000;
//                   CarStatusNode.expyaw = Unify_Yaw(CarStatusNode.start_yaw-180);
                   CarStatusNode.TURN_over=1;
//                   Element_count++;
               }
               break;
           case PRE_END:
               //if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
               CarStatusNode.forced_changed_point_distance=Basic[STRAIGHT_ROAD].Change_Point_Distance;
               if(endpoint_judge())//终点判断
               {
                   Manual_Flag_Inf.remotecontrol = 3;
                   Road_state=PREPARE_START;
                   Element_count=0;
               }
               break;
           default:
               break;
       }

}
void Sub2_state_function(void)
{
    static int Element_count=0;
    //准备区域
    if(Manual_Flag_Inf.Depart_flag&&Element_count==0){IMU_Get_ZeroDrift();}//自动获取0偏//加速度计校准
    //正式状态机
    switch(Road_state)//Road_state为全局变量
    {
        case PREPARE_START:
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PREPARE_START].expect_speed;
            if(Manual_Flag_Inf.Depart_flag)//发车标志位
            {
                Manual_Flag_Inf.Depart_flag=0;
                CarStatusNode.start_yaw=CarStatusNode.yaw;
//                system_delay_ms(2000);
                if(!Manual_Flag_Inf.Depart_Waitting_GetStart)
                {
                    if(!Manual_Flag_Inf.Point_Corret_Flag)//不做起点修正直接发车
                    {
                        Element_count=0;
                        Road_state=STRAIGHT_ROAD;
                        //Manual_Flag_Inf.tft180_disable_flag=1;//1
                        PwmInfNode.MotoDir  = 1;//0
                        break;
                    }else//开始获取起点
                    {
                        Manual_Flag_Inf.Start_Get_startpoint=1;
                        Manual_Flag_Inf.Depart_Waitting_GetStart=1;
                    }
                }
            }
            if(Manual_Flag_Inf.Depart_Waitting_GetStart&&Manual_Flag_Inf.Got_startpoint_Flag)//起点修正的发车
            {


                    Element_count=0;
                    Road_state=STRAIGHT_ROAD;
                    Manual_Flag_Inf.tft180_disable_flag=0;//1
                    PwmInfNode.MotoDir = 1;//0
                    Manual_Flag_Inf.Got_startpoint_Flag = 0;
                    Manual_Flag_Inf.Depart_Waitting_GetStart = 0;
                    break;
            }
            break;
        case SYNCHRONIZED_YAW:
            Manual_Flag_Inf.Beep_Level=0;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
            if(!Manual_Flag_Inf.Servo_Control_Mode) PwmInfNode.ServoDuty=PwmInfNode.ServoMid;
            else
            {
                Cascade_Zerogyro_Z_Control();//串级pid
            }
            break;
        case STRAIGHT_ROAD:
            CarStatusNode.forced_changed_point_distance=Basic[STRAIGHT_ROAD].Change_Point_Distance;
            //if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
            //阶梯加速
            if(!Manual_Flag_Inf.Motor_Control_Mode){if(PwmInfNode.MotoDuty<Basic[STRAIGHT_ROAD].expect_speed)PwmInfNode.MotoDuty+=80;else PwmInfNode.MotoDuty=Basic[STRAIGHT_ROAD].expect_speed;}
            Manual_Flag_Inf.Beep_Level=0;
            switch(StateSet.Status_Order[Element_count])
            {
                /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                //                        20届新增
                //////////////////////////////////////////////////////////////////////////////////
                case SHARP_NUM:
                    if(CarStatusNode.Read_count>=StateSet.sharp_data.Sharp_Count-Basic[PRE_SHARP].Reduction_Count)
                    {
                        Road_state=PRE_SHARP;
                    }
                    break;
                case S_SHAPE_NUM:
                    if(CarStatusNode.Read_count>=StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_S_SHAPE].Reduction_Count)
                    {
                        Road_state=PRE_S_SHAPE;
                    }
                    break;
                default:
                    break;
            }
            break;

            /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            //                              20届新增
            //////////////////////////////////////////////////////////////////////////////////

        case PRE_SHARP:
            //Manual_Flag_Inf.Beep_Level=1;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_SHARP].Change_Point_Distance;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_SHARP].expect_speed;
            CarStatusNode.s_sharp_last_flag=0;
            if(Sharp_Judge())
            {
                Road_state=SHARP_TURN;
            }
            break;
        case SHARP_TURN:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[SHARP_TURN].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[SHARP_TURN].Change_Point_Distance;
            if(fabs(Get_MinErrorYaw(CarStatusNode.yaw,Unify_Yaw(CarStatusNode.start_yaw-180)))<10)
            {
                if(!Element_Toggle(Element_count)){
                    CarStatusNode.TURN_over=1;
                    Road_state=STRAIGHT_ROAD;
                }
                Element_count++;
            }
            break;
        case PRE_S_SHAPE:
            //Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_S_SHAPE].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_S_SHAPE].Change_Point_Distance;
            //if(CarStatusNode.Read_count==StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]])
            if(CarStatusNode.Read_count>=StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]])
            {
                Road_state=S_SHAPE_ROAD;
            }
            break;
        case S_SHAPE_ROAD: // 当前道路类型为 S 形道路
                   // Manual_Flag_Inf.Beep_Level = 1; // 设置蜂鸣器等级为 1，可能用于提示或其他功能
                    if (!Manual_Flag_Inf.Motor_Control_Mode) // 如果不是手动控制模式
                    PwmInfNode.MotoDuty = Basic[S_SHAPE_ROAD].expect_speed; // 设置电机 PWM 占空比为 S 形道路的期望速度
                    CarStatusNode.forced_changed_point_distance = Basic[S_SHAPE_ROAD].Change_Point_Distance; // 设置强制变道点距离为 S 形道路的变道点距离
                    static int cut_way = -1; // 定义静态变量 cut_way，用于记录切弯方向，-1 表示从右往左切，1 表示从左往右切
                    // 判断当前是否处于 S 形道路的奇数段
                    if ((CarStatusNode.Read_count - StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]]) % 2 == 1)
                    {
                        float expcutyaw = get_two_points_azimuth(CarStatusNode.expx, CarStatusNode.expy, CarStatusNode.nextexpx, CarStatusNode.nextexpy); // 计算期望切弯方向的偏航角
                        // 如果当前是从右往左切且满足以下条件之一：
                        // 1. 当前偏航角与起始偏航角减去判断偏航角差值后的偏航角差值大于 -5 度
                        // 2. 当前偏航角与期望切弯方向的偏航角差值大于 -5 度
                        if (cut_way == -1 && (Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw - Basic[S_SHAPE_ROAD].Judge_GapYaw - 180), CarStatusNode.yaw) > -5 || Get_MinErrorYaw(expcutyaw, CarStatusNode.yaw) > -5))
                        {
                            CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                            cut_way = -cut_way; // 改变切弯方向
                        }
                        // 如果当前是从左往右切且满足以下条件之一：
                        // 1. 当前偏航角与起始偏航角加上判断偏航角差值后的偏航角差值小于 5 度
                        // 2. 当前偏航角与期望切弯方向的偏航角差值小于 5 度
                        else if (cut_way == 1 && (Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw + Basic[S_SHAPE_ROAD].Judge_GapYaw - 180), CarStatusNode.yaw) < 5 || Get_MinErrorYaw(expcutyaw, CarStatusNode.yaw) < 5))
                        {
                            CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                            cut_way = -cut_way; // 改变切弯方向
                        }
                        if (CarStatusNode.Read_count >= StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]] + (StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[Element_count]] - 1) * 2)
                          {
                                 if (!Element_Toggle(Element_count)){
                                      CarStatusNode.s_sharp_last_flag=1;
                                      CarStatusNode.s_sharp_last_offset = -CarStatusNode.s_sharp_last_offset;
                                      Road_state = STRAIGHT_ROAD;}
                                      Element_count++; // 增加元素计数
                          }

                    }
                    // 如果当前处于 S 形道路的偶数段
                    else if ((CarStatusNode.Read_count - StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]]) % 2 == 0)
                    {
                        // 如果当前偏航角与起始偏航角减去 180 度后的偏航角差值小于 5 度
                        // 这里注释掉的部分可能是之前的逻辑，可能是为了判断车辆是否接近直线行驶状态
                        //   if (fabs(Get_MinErrorYaw(CarStatusNode.yaw, Unify_Yaw(CarStatusNode.start_yaw - 180))) < 5)
                        {
                            // 如果当前读取计数等于 S 形道路的起始计数加上桶数减 1 再乘以 2
                            //if (CarStatusNode.Read_count >= StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]] + (StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[Element_count]] - 1) * 2)

                            CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                        }
                    }
                    break;
        case PRE_END:
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[STRAIGHT_ROAD].Change_Point_Distance;
            if(endpoint_judge())//终点判断
            {
                Manual_Flag_Inf.remotecontrol = 3;
                Road_state=PREPARE_START;
                Element_count=0;
            }
            break;
        /////////////////////////////////////////////////////////////////////////////////////////////////////
        //                                       20届新增元素                                                //
        ////////////////////////////////////////////////////////////////////////////////////////////////////

        default:
            break;
    }
}
void state_function(void)
{
    static int Element_count=0;
    //准备区域
    if(Manual_Flag_Inf.Depart_flag&&Element_count==0){IMU_Get_ZeroDrift();}//自动获取0偏//加速度计校准
    //正式状态机
    switch(Road_state)//Road_state为全局变量
    {
        case PREPARE_START:
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PREPARE_START].expect_speed;
            if(Manual_Flag_Inf.Depart_flag)//发车标志位
            {
                Manual_Flag_Inf.Depart_flag=0;
                CarStatusNode.start_yaw=CarStatusNode.yaw;
//                system_delay_ms(2000);
                if(!Manual_Flag_Inf.Depart_Waitting_GetStart)
                {
                    if(!Manual_Flag_Inf.Point_Corret_Flag)//不做起点修正直接发车
                    {
                        Element_count=0;
                        Road_state=STRAIGHT_ROAD;
                        //Manual_Flag_Inf.tft180_disable_flag=1;//1
                        PwmInfNode.MotoDir  = 1;//0
                        break;
                    }else//开始获取起点
                    {
                        Manual_Flag_Inf.Start_Get_startpoint=1;
                        Manual_Flag_Inf.Depart_Waitting_GetStart=1;
                    }
                }
            }
            if(Manual_Flag_Inf.Depart_Waitting_GetStart&&Manual_Flag_Inf.Got_startpoint_Flag)//起点修正的发车
            {


                    Element_count=0;
                    Road_state=STRAIGHT_ROAD;
                    Manual_Flag_Inf.tft180_disable_flag=0;//1
                    PwmInfNode.MotoDir = 1;//0
                    Manual_Flag_Inf.Got_startpoint_Flag = 0;
                    Manual_Flag_Inf.Depart_Waitting_GetStart = 0;
                    break;
            }
            break;
        case SYNCHRONIZED_YAW:
            Manual_Flag_Inf.Beep_Level=0;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
            if(!Manual_Flag_Inf.Servo_Control_Mode) PwmInfNode.ServoDuty=PwmInfNode.ServoMid;
            else
            {
                Cascade_Zerogyro_Z_Control();//串级pid
            }
            break;
        case STRAIGHT_ROAD:
            CarStatusNode.forced_changed_point_distance=Basic[STRAIGHT_ROAD].Change_Point_Distance;
            //if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
            //阶梯加速
            if(!Manual_Flag_Inf.Motor_Control_Mode){if(PwmInfNode.MotoDuty<Basic[STRAIGHT_ROAD].expect_speed)PwmInfNode.MotoDuty+=80;
                                                    else PwmInfNode.MotoDuty=Basic[STRAIGHT_ROAD].expect_speed;}
            Manual_Flag_Inf.Beep_Level=0;
            switch(StateSet.Status_Order[Element_count])
            {
                case HILL_NUM:
                    if(CarStatusNode.Read_count>=StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_HILL].Reduction_Count)
                    {
                        Road_state=PRE_HILL;
                    }
                    break;
                /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                //                        20届新增
                //////////////////////////////////////////////////////////////////////////////////
                case BUMPY_NUM:
                    if(CarStatusNode.Read_count>=StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_BUMPY_ROAD].Reduction_Count)
                    {
                        Road_state=PRE_BUMPY_ROAD;
                    }
                    break;
                case BRIDGE_NUM:
                    if(CarStatusNode.Read_count>=StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_BRIDGE].Reduction_Count)
                    {
                        Road_state=PRE_BRIDGE;
                    }
                    break;
                case LAWN_NUM:
                    if(CarStatusNode.Read_count>=StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_LAWN].Reduction_Count)
                    {
                        Road_state=PRE_LAWN;
                    }
                    break;
                case SHARP_NUM:
                    if(CarStatusNode.Read_count>=StateSet.sharp_data.Sharp_Count-Basic[PRE_SHARP].Reduction_Count)
                    {
                        Road_state=PRE_SHARP;
                    }
                    break;
                case WRAP_NUM:
                    if(CarStatusNode.Read_count>=StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_WRAPPING].Reduction_Count)
                    {
                        Road_state=PRE_WRAPPING;
                    }
                    break;
                case S_SHAPE_NUM:
                    if(CarStatusNode.Read_count>=StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]]-Basic[PRE_S_SHAPE].Reduction_Count)
                    {
                        Road_state=PRE_S_SHAPE;
                    }
                    break;
            }
            break;
        case PRE_HILL:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_HILL].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_HILL].Change_Point_Distance;
            //if(CarStatusNode.imuPitch>=Basic[HILL].Hill_JudgeRoll)
            Road_state=HILL;
            break;
        case HILL:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[HILL].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[HILL].Change_Point_Distance;
            //if(CarStatusNode.imuPitch<Basic[HILL].Hill_JudgeRoll&&CarStatusNode.imuPitch>0&&CarStatusNode.Read_count>1+StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[Element_count]])
            if(CarStatusNode.Read_count>1+StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[Element_count]])
           {
                if(!Element_Toggle(Element_count))
                    Road_state=STRAIGHT_ROAD;
                Element_count++;
            }
            break;
            /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
            //                              20届新增
            //////////////////////////////////////////////////////////////////////////////////
        case PRE_BUMPY_ROAD:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_BUMPY_ROAD].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_BUMPY_ROAD].Change_Point_Distance;
            if(CarStatusNode.Read_count>1+StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[Element_count]])
            {   Road_state=BUMPY_ROAD;  }
            break;
        case BUMPY_ROAD:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[BUMPY_ROAD].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[BUMPY_ROAD].Change_Point_Distance;
            //if(CarStatusNode.imuPitch<Basic[HILL].Hill_JudgeRoll&&CarStatusNode.imuPitch>0&&CarStatusNode.Read_count>1+StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[Element_count]])
            if(CarStatusNode.Read_count>1+StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[Element_count]])
           {
                if(!Element_Toggle(Element_count))
                    Road_state=STRAIGHT_ROAD;
                Element_count++;
            }
            break;
        case PRE_BRIDGE:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_BRIDGE].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_BRIDGE].Change_Point_Distance;
            if(CarStatusNode.Read_count>1+StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[Element_count]])
            {   Road_state=BRIDGE;}
            break;
        case BRIDGE:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[BRIDGE].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[BRIDGE].Change_Point_Distance;
            if(CarStatusNode.Read_count>1+StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[Element_count]])
           {
                if(!Element_Toggle(Element_count)){
                Road_state=STRAIGHT_ROAD;
                if(StraightPID.kp<28)StraightPID.kp=31;
                }
                Element_count++;
            }
            break;
        case PRE_LAWN:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_LAWN].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_LAWN].Change_Point_Distance;
            if(CarStatusNode.Read_count==StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[Element_count]])
            {
                Road_state=LAWN;
            }
            break;
        case LAWN:
            ////Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[LAWN].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[LAWN].Change_Point_Distance;
            if(CarStatusNode.Read_count>1+StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[Element_count]])
           {
                if(!Element_Toggle(Element_count))
                    Road_state=STRAIGHT_ROAD;
                Element_count++;
            }
            break;
        case PRE_SHARP:
            //Manual_Flag_Inf.Beep_Level=1;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_SHARP].Change_Point_Distance;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_SHARP].expect_speed;
            CarStatusNode.s_sharp_last_flag=0;
            if(Sharp_Judge())
            {
                Road_state=SHARP_TURN;
            }
            break;
        case SHARP_TURN:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[SHARP_TURN].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[SHARP_TURN].Change_Point_Distance;
            if(fabs(Get_MinErrorYaw(CarStatusNode.yaw,Unify_Yaw(CarStatusNode.start_yaw-180)))<10)
            {
                if(!Element_Toggle(Element_count)){
                    CarStatusNode.TURN_over=1;
                    Road_state=STRAIGHT_ROAD;
                }
                Element_count++;
            }
            break;
        case PRE_WRAPPING:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_WRAPPING].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_WRAPPING].Change_Point_Distance;
            static int Cal_count=0;
            if(CarStatusNode.Read_count<StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[Element_count]])
            {
                CarStatusNode.Interrupt_Change_Point=1;
            }
            else if(CarStatusNode.Read_count==StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[Element_count]])
            {
                if(!Cal_count)
                {
                    CarStatusNode.Dots_GPSx=(CarStatusNode.expx+CarStatusNode.nextexpx)/2;
                    CarStatusNode.Dots_GPSy=(CarStatusNode.expy+CarStatusNode.nextexpy)/2;
                    Cal_count++;
                    CarStatusNode.Cal_DotYawFlag=1;
                    CarStatusNode.Dots_x=CarStatusNode.x-GetDistant(CarStatusNode.expx,CarStatusNode.expy,CarStatusNode.Dots_GPSx,CarStatusNode.expy);
                    CarStatusNode.Dots_y=CarStatusNode.y-GetDistant(CarStatusNode.expx,CarStatusNode.expy,CarStatusNode.expx,CarStatusNode.Dots_GPSy);
                    Get_tangential_angle();//计算与圆心的实际半径与角度
                }
            }
            if(fabs(Get_MinErrorYaw(CarStatusNode.expwrapyaw,Unify_Yaw(CarStatusNode.start_yaw-180)))<10||fabs(Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw+90),CarStatusNode.nextexpyaw))<10)
            {
                Road_state=WRAPPING_BARREL;
                CarStatusNode.Interrupt_Change_Point=2;
                CarStatusNode.Radius_ClosedFlag=1;
                CarStatusNode.Cal_Rotation_Angle_flag=1;
                RadiusClosed_pattern=Counterclockwise;
                Cal_count=0;
            }
            break;
        case WRAPPING_BARREL:
            Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[WRAPPING_BARREL].expect_speed;
            CarStatusNode.Dots_SetRadius=Basic[WRAPPING_BARREL].SetRadius;
            if(fabs(Get_MinErrorYaw(CarStatusNode.yaw,Unify_Yaw(CarStatusNode.start_yaw-180)))<5&&CarStatusNode.Plasmids_rotation<-270)
            {
                CarStatusNode.Radius_ClosedFlag=0;
                CarStatusNode.Cal_Rotation_Angle_flag=0;
                CarStatusNode.Cal_DotYawFlag=0;
                if(!Element_Toggle(Element_count))
                    Road_state=STRAIGHT_ROAD;
                Element_count++;
            }
            break;
        case PRE_S_SHAPE:
            //Manual_Flag_Inf.Beep_Level=1;
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[PRE_S_SHAPE].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[PRE_S_SHAPE].Change_Point_Distance;
            //if(CarStatusNode.Read_count==StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]])
            if(CarStatusNode.Read_count>=StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]])
            {
                Road_state=S_SHAPE_ROAD;
            }
            break;
        case S_SHAPE_ROAD: // 当前道路类型为 S 形道路
                   // Manual_Flag_Inf.Beep_Level = 1; // 设置蜂鸣器等级为 1，可能用于提示或其他功能
                    if (!Manual_Flag_Inf.Motor_Control_Mode) // 如果不是手动控制模式
                    PwmInfNode.MotoDuty = Basic[S_SHAPE_ROAD].expect_speed; // 设置电机 PWM 占空比为 S 形道路的期望速度
                    CarStatusNode.forced_changed_point_distance = Basic[S_SHAPE_ROAD].Change_Point_Distance; // 设置强制变道点距离为 S 形道路的变道点距离
                    static int cut_way = -1; // 定义静态变量 cut_way，用于记录切弯方向，-1 表示从右往左切，1 表示从左往右切
                    // 判断当前是否处于 S 形道路的奇数段
                    float expcutyaw = get_two_points_azimuth(CarStatusNode.expx, CarStatusNode.expy, CarStatusNode.nextexpx, CarStatusNode.nextexpy); // 计算期望切弯方向的偏航角

                    if ((CarStatusNode.Read_count - StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]]) % 2 == 1)
                    {
                       // float expcutyaw = get_two_points_azimuth(CarStatusNode.expx, CarStatusNode.expy, CarStatusNode.nextexpx, CarStatusNode.nextexpy); // 计算期望切弯方向的偏航角
                        // 如果当前是从右往左切且满足以下条件之一：
                        // 1. 当前偏航角与起始偏航角减去判断偏航角差值后的偏航角差值大于 -5 度
                        // 2. 当前偏航角与期望切弯方向的偏航角差值大于 -5 度
                        if (cut_way == -1 && (Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw - Basic[S_SHAPE_ROAD].Judge_GapYaw - 180), CarStatusNode.yaw) > -5 || Get_MinErrorYaw(expcutyaw, CarStatusNode.yaw) > -5))
                        {
                            CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                            cut_way = -cut_way; // 改变切弯方向
                        }
                        // 如果当前是从左往右切且满足以下条件之一：
                        // 1. 当前偏航角与起始偏航角加上判断偏航角差值后的偏航角差值小于 5 度
                        // 2. 当前偏航角与期望切弯方向的偏航角差值小于 5 度
                        else if (cut_way == 1 && (Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw + Basic[S_SHAPE_ROAD].Judge_GapYaw - 180), CarStatusNode.yaw) < 5 || Get_MinErrorYaw(expcutyaw, CarStatusNode.yaw) < 5))
                        {
                            CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                            cut_way = -cut_way; // 改变切弯方向
                        }
                        if (CarStatusNode.Read_count >= StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]] + (StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[Element_count]] - 1) * 2)
                          {
                                 if (!Element_Toggle(Element_count)){
                                      CarStatusNode.s_sharp_last_flag=1;
                                      CarStatusNode.s_sharp_last_offset = -CarStatusNode.s_sharp_last_offset;
                                      Road_state = STRAIGHT_ROAD;}
                                      Element_count++; // 增加元素计数
                          }

                    }
                    // 如果当前处于 S 形道路的偶数段
                    else if ((CarStatusNode.Read_count - StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]]) % 2 == 0)
                    {
                        // 如果当前偏航角与起始偏航角减去 180 度后的偏航角差值小于 5 度
                        // 这里注释掉的部分可能是之前的逻辑，可能是为了判断车辆是否接近直线行驶状态
                        //   if (fabs(Get_MinErrorYaw(CarStatusNode.yaw, Unify_Yaw(CarStatusNode.start_yaw - 180))) < 5)
                        {
                            // 如果当前读取计数等于 S 形道路的起始计数加上桶数减 1 再乘以 2
                            //if (CarStatusNode.Read_count >= StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[Element_count]] + (StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[Element_count]] - 1) * 2)
                            if (cut_way == 1 && (Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw - Basic[S_SHAPE_ROAD].Judge_GapYaw - 180), CarStatusNode.yaw) > -5 || Get_MinErrorYaw(expcutyaw, CarStatusNode.yaw) > -5))
                                                    {
                                                        CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                                                      //  cut_way = -cut_way; // 改变切弯方向
                                                    }
                                                    // 如果当前是从左往右切且满足以下条件之一：
                                                    // 1. 当前偏航角与起始偏航角加上判断偏航角差值后的偏航角差值小于 5 度
                                                    // 2. 当前偏航角与期望切弯方向的偏航角差值小于 5 度
                            else if (cut_way == -1 && (Get_MinErrorYaw(Unify_Yaw(CarStatusNode.start_yaw + Basic[S_SHAPE_ROAD].Judge_GapYaw - 180), CarStatusNode.yaw) < 5 || Get_MinErrorYaw(expcutyaw, CarStatusNode.yaw) < 5))
                                                    {
                                                        CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                                                   //     cut_way = -cut_way; // 改变切弯方向
                                                    }

                           // CarStatusNode.Interrupt_Change_Point = 1; // 触发强制变道点
                        }
                    }
                    break;
        case PRE_END:
            if(!Manual_Flag_Inf.Motor_Control_Mode)PwmInfNode.MotoDuty =Basic[STRAIGHT_ROAD].expect_speed;
            CarStatusNode.forced_changed_point_distance=Basic[STRAIGHT_ROAD].Change_Point_Distance;
            if(endpoint_judge())//终点判断
            {
                Manual_Flag_Inf.remotecontrol = 3;
                Road_state=PREPARE_START;
                Element_count=0;
            }
            break;
        /////////////////////////////////////////////////////////////////////////////////////////////////////
        //                                       20届新增元素                                                //
        ////////////////////////////////////////////////////////////////////////////////////////////////////

        default:
            break;
    }
}
int Element_Toggle(int EleCount)//元素切换判断是否还要进一次直道
{//StateSet.Element_Num =
    if(EleCount+1==StateSet.Element_Num)//下一个如果就是，那就全部结束了，因为EleCount是从0开始
    {
        Road_state=PRE_END;
        return 1;
    }
    switch(StateSet.Status_Order[EleCount+1])
    {
        case HILL_NUM:
            if(CarStatusNode.Read_count>=StateSet.hill_data.Hill_Count[StateSet.StatusOrder_Count[EleCount+1]]-Basic[PRE_HILL].Reduction_Count)
            {
                Road_state=PRE_HILL;
                return 1;
            }
            break;
        case SHARP_NUM:
            if(CarStatusNode.Read_count>=StateSet.sharp_data.Sharp_Count-Basic[PRE_SHARP].Reduction_Count)
            {
                Road_state=PRE_SHARP;
                return 1;
            }
            break;
        case WRAP_NUM:
            if(CarStatusNode.Read_count>=StateSet.wrap_data.Wrap_Count[StateSet.StatusOrder_Count[EleCount+1]]-Basic[PRE_WRAPPING].Reduction_Count)
            {
                Road_state=PRE_WRAPPING;
                return 1;
            }
            break;
        case S_SHAPE_NUM:
            if(CarStatusNode.Read_count>=StateSet.s_shape_data.S_SHAPE_Count[StateSet.StatusOrder_Count[EleCount+1]]-Basic[PRE_S_SHAPE].Reduction_Count)
            {
                Road_state=PRE_S_SHAPE;
                return 1;
            }
            break;
        /////////////////////////////////////////////////////////////////////////////////////////////////////
        //                                       20届新增元素                                                //
        ////////////////////////////////////////////////////////////////////////////////////////////////////
        case BUMPY_NUM:
            if(CarStatusNode.Read_count>=StateSet.bumpy_data.BUMPY_Count[StateSet.StatusOrder_Count[EleCount+1]]-Basic[PRE_BUMPY_ROAD].Reduction_Count)
            {
                Road_state=PRE_BUMPY_ROAD;
                return 1;
            }
            break;
        case BRIDGE_NUM:
            if(CarStatusNode.Read_count>=StateSet.bridge_data.BRIDGE_Count[StateSet.StatusOrder_Count[EleCount+1]]-Basic[PRE_BRIDGE].Reduction_Count)
            {
                Road_state=PRE_BRIDGE;
                return 1;
            }
            break;
        case LAWN_NUM:
            if(CarStatusNode.Read_count>=StateSet.lawn_data.LAWN_Count[StateSet.StatusOrder_Count[EleCount+1]]-Basic[PRE_LAWN].Reduction_Count)
            {
                Road_state=PRE_LAWN;
                return 1;
            }
            break;
        default:
            break;
    }
    return 0;
}
int Start_Check(void)//起点是否适合发车检查 没用上
{   //与期望预期角度小于5°
    if(fabs(Get_MinErrorYaw(CarStatusNode.expyaw,CarStatusNode.yaw))<=5)
        return 1;
    else
        return 0;
}

ELEMENT element=HILL_NUM;
int Pre_SetShowMode=0;
int s_elecount=0;
void Preset_State(void)//状态机预设
{
    ////////////////////////////显示部分///////////////////////////
    ips114_draw_line(0,DataShowVar.LineValue*8,154,DataShowVar.LineValue*8,RGB565_GREEN);
    ips114_draw_line(0,DataShowVar.LineValue*8+8,154,DataShowVar.LineValue*8+8,RGB565_GREEN);
    ips114_draw_line(0,DataShowVar.LineValue*8,0,DataShowVar.LineValue*8+8,RGB565_GREEN);
    ips114_draw_line(154,DataShowVar.LineValue*8,154,DataShowVar.LineValue*8+8,RGB565_GREEN);
    LineStatusNode LineVar;
    LineVar=LINE1;
    if(!Pre_SetShowMode)
    {
        /* Line01*/ DisplayStr(0,row(LineVar),"PreSet_State");              DisplayStr(80,row(LineVar),"PAGE1");
        /* Line02*/ LineVar++; DisplayStr(0,row(LineVar),"PreSet_Flah_W");  DisplayInt(80,row(LineVar),StateSet.PreSet_Flash,1);
        /* Line03*/ LineVar++; DisplayStr(0,row(LineVar),"Direction");      switch(RecordNode.direction){
                                                                                   case East:   DisplayStr(80,row(LineVar),"East");break;
                                                                                   case South:   DisplayStr(80,row(LineVar),"South");break;
                                                                                   case West:   DisplayStr(80,row(LineVar),"West");break;
                                                                                   case North:   DisplayStr(80,row(LineVar),"North");break;
                                                                                   default : break;}
        /* Line04*/ LineVar++; DisplayStr(0,row(LineVar),"PreSet_Clear");   DisplayInt(80,row(LineVar),StateSet.PreSet_Clear,1);
        /* Line05*/ LineVar++; DisplayStr(0,row(LineVar),"Path");
        if(StateSet.Path==Left)  DisplayStr(80,row(LineVar),"Left");else    DisplayStr(80,row(LineVar),"Right");
        /* Line06*/ LineVar++; DisplayStr(0,row(LineVar),"State_count");    DisplayInt(80,row(LineVar),StateSet.State_count,2);
        /* Line07*/ LineVar++; DisplayStr(0,row(LineVar),"State_Set");      DisplayInt(80,row(LineVar),Manual_Flag_Inf.State_SetFlag,1);
        /* Line08*/ LineVar++; DisplayStr(0,row(LineVar),"State_Choose");
        switch(element)
        {
            case HILL_NUM:
                DisplayStr(80,row(LineVar),"HILL");
                /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"HILL_NUM"); DisplayInt(80,row(LineVar),StateSet.hill_data.Hill_Num,1);
                break;
            case BUMPY_NUM:
                DisplayStr(80,row(LineVar),"BUMPY");
                /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"BUMPY_NUM"); DisplayInt(80,row(LineVar),StateSet.bumpy_data.BUMPY_Num,1);
                break;
            case BRIDGE_NUM:
                DisplayStr(80,row(LineVar),"BRIDGE");
                /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"BRIDGE_NUM"); DisplayInt(80,row(LineVar),StateSet.bridge_data.BRIDGE_Num,1);
                break;
            case LAWN_NUM:
                DisplayStr(80,row(LineVar),"LAWN");
                /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"LAWN_NUM"); DisplayInt(80,row(LineVar),StateSet.lawn_data.LAWN_Num,1);
                break;
            case SHARP_NUM:
                DisplayStr(80,row(LineVar),"SHARP");
                break;
            case WRAP_NUM:
                DisplayStr(80,row(LineVar),"WRAP");
                /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"WRAP_NUM");DisplayInt(80,row(LineVar),StateSet.wrap_data.Wrap_Num,1);
                break;
            case S_SHAPE_NUM:
                DisplayStr(80,row(LineVar),"S_SHAPE");
                /* Line09*/ LineVar++; DisplayStr(0,row(LineVar),"S_SHAPE_NUM");DisplayInt(80,row(LineVar),StateSet.s_shape_data.S_SHAPE_Num,1);
                /* Line10*/ LineVar++; DisplayStr(0,row(LineVar),"S_COUNT");DisplayInt(80,row(LineVar),s_elecount,1);
                /* Line11*/ LineVar++; DisplayStr(0,row(LineVar),"Barrel_Num");DisplayInt(80,row(LineVar),StateSet.s_shape_data.Barrel_Num[s_elecount],2);
                switch(DataShowVar.LineValue)
                {
                    case LINE10:DebugI(&s_elecount,1);break;
                    case LINE11:DebugI(&StateSet.s_shape_data.Barrel_Num[s_elecount],1);break;
                    default:break;
                }
                break;
        }
    //纯显示部分
    for(int i=0;i<StateSet.Element_Num&&LineVar<LINE15;i++)
    {
        LineVar++; DisplayInt(0,row(LineVar),i,2);DisplayStr(12,row(LineVar),":");DisplayStr(12,row(LineVar),":");
        switch(StateSet.Status_Order[i])
        {
            case HILL_NUM:
                DisplayStr(20,row(LineVar),"HILL");
                DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                break;
            case LAWN_NUM:
                DisplayStr(20,row(LineVar),"LAWN");
                DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                break;
            case BRIDGE_NUM:
                DisplayStr(20,row(LineVar),"BRIDGE");
                DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                break;
            case BUMPY_NUM:
                DisplayStr(20,row(LineVar),"BUMPY");
                DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                break;
            case SHARP_NUM:
                DisplayStr(20,row(LineVar),"SHARP");
                break;
            case WRAP_NUM:
                DisplayStr(20,row(LineVar),"WRAP");
                DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                break;
            case S_SHAPE_NUM:
                DisplayStr(20,row(LineVar),"S_SHAPE");
                DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                DisplayInt(100,row(LineVar),StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]],2);
                break;
        }
    }
    ////////////////////总体调试部分////////////////////////
    switch(DataShowVar.LineValue)
    {
    case LINE1:Change_PageMode(&Pre_SetShowMode);
        break;
    case LINE2:
        if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            StateSet.PreSet_Flash=!StateSet.PreSet_Flash;
        if(StateSet.PreSet_Flash)
        {
            Preset_StateFlash_Write();
            StateSet.PreSet_Flash=!StateSet.PreSet_Flash;
        }
        break;
    case LINE3:
//            if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
//                StateSet.PreSet_Read=!StateSet.PreSet_Read;
//            if(StateSet.PreSet_Read)
//            {
//                Preset_StateFlash_Read(StateSet.Path);
//                StateSet.PreSet_Read=!StateSet.PreSet_Read;
//            }
        if(KeyMessage.KeyValue==KEY_RIGHT)
            RecordNode.direction+=1;
        if(KeyMessage.KeyValue==KEY_LEFT)
            RecordNode.direction-=1;
          if(RecordNode.direction>North)RecordNode.direction=East;
          if(RecordNode.direction<East)RecordNode.direction=North;
            break;
    case LINE4:
        if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
            StateSet.PreSet_Clear=!StateSet.PreSet_Clear;
        if(StateSet.PreSet_Clear)
        {
            Preset_Clear();
            StateSet.PreSet_Clear=!StateSet.PreSet_Clear;
        }
        break;
    case LINE5:
          if(KeyMessage.KeyValue==KEY_RIGHT||KeyMessage.KeyValue==KEY_LEFT)
          {
              if(StateSet.Path==Left)
                  StateSet.Path++;
              else
                  StateSet.Path--;
          }
          break;
      case LINE6:DebugI(&StateSet.State_count,1);
          break;
      case LINE7:DebugI(&Manual_Flag_Inf.State_SetFlag,1);
        if(Manual_Flag_Inf.State_SetFlag)
        {
          if(StateSet.State_count<State_ArrayNum)
          {
              StateSet.Status_Order[StateSet.State_count]=element;
              StateSet.StatusOrder_Count[StateSet.State_count]=StateSet.Element_Sum[element];
              if(element==S_SHAPE_NUM)
              {
                  s_elecount++;
              }
              StateSet.Element_Sum[element]++;

              StateSet.State_count++;
              if(StateSet.State_count>StateSet.Element_Num)
                  StateSet.Element_Num=StateSet.State_count;

          }
          Manual_Flag_Inf.State_SetFlag=0;
        }
        break;
      case LINE8:
        if(KeyMessage.KeyValue==KEY_RIGHT)
        {
            DisplayCls(BLACK);
//            if(element==S_SHAPE_NUM)
            if(element==LAWN_NUM)
                element=HILL_NUM;
            else
                element++;
        }
        if(KeyMessage.KeyValue==KEY_LEFT)
        {
            DisplayCls(BLACK);
            if(element==HILL_NUM)
                //element=S_SHAPE_NUM;
                element=LAWN_NUM;
            else
                element--;
        }
        break;
      default: break;
    }
    }else
    {
        DisplayStr(80,row(LineVar),"PAGE2");
        for(int i=0;i<StateSet.Element_Num;i++)
        {
            LineVar++; DisplayInt(0,row(LineVar),i,2);DisplayStr(12,row(LineVar),":");DisplayStr(12,row(LineVar),":");
            switch(StateSet.Status_Order[i])
            {
                case HILL_NUM:
                    DisplayStr(20,row(LineVar),"HILL");
                    DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                    break;
                case BUMPY_NUM:
                    DisplayStr(20,row(LineVar),"BUMPY");
                    DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                    break;
                case BRIDGE_NUM:
                    DisplayStr(20,row(LineVar),"BRIDGE");
                    DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                    break;
                case LAWN_NUM:
                    DisplayStr(20,row(LineVar),"LAWN");
                    DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                    break;
                case SHARP_NUM:
                    DisplayStr(20,row(LineVar),"SHARP");
                    break;
                case WRAP_NUM:
                    DisplayStr(20,row(LineVar),"WRAP");
                    DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                    break;
                case S_SHAPE_NUM:
                    DisplayStr(20,row(LineVar),"S_SHAPE");
                    DisplayInt(80,row(LineVar),StateSet.StatusOrder_Count[i],2);
                    DisplayInt(100,row(LineVar),StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]],2);
                    break;
            }
        }
        switch(DataShowVar.LineValue)
       {
            case LINE1:Change_PageMode(&Pre_SetShowMode);
                break;
            default: break;
       }
    }

}

void Preset_StateFlash_Write(void)
{
    if(StateSet.Path==Left)
        f_open(file,FATFSStateNode.RoadLInf,FA_WRITE|FA_CREATE_ALWAYS);
    else
        f_open(file,FATFSStateNode.RoadRInf,FA_WRITE|FA_CREATE_ALWAYS);

    char str[]="#Direction";
    f_write(file,str,strlen(str),&bw);
    f_write(file,"\n",1,&bw);

    f_write(file,"$,",2,&bw);
    char data[20];
    memset(data,0,sizeof data);
    //RecordNode.direction
    //sprintf(data,"%d",RecordNode.DirectionInt);
   //    sprintf(data,"%d",RecordNode.direction);
    switch (RecordNode.direction)
        {
            case 0: // 如果方向整数值为0，表示东方向
                f_write(file,"0",1,&bw);
                break;
            case 1: // 如果方向整数值为1，表示南方向
                f_write(file,"1",1,&bw);
                break;
            case 2: // 如果方向整数值为2，表示西方向
                f_write(file,"2",1,&bw);
                break;
            case 3: // 如果方向整数值为3，表示北方向
                f_write(file,"3",1,&bw);
                break;
            default: // 其他情况不处理
                f_write(file,"7",1,&bw);
        }
//    f_write(file,data,strlen(data),&bw);
    f_write(file,",",1,&bw);
    f_write(file,"\n",1,&bw);

    strcpy(str,"#Element_Num");
    f_write(file,str,strlen(str),&bw);
    f_write(file,"\n",1,&bw);

    f_write(file,"$,",2,&bw);
    memset(data,0,sizeof data);
    sprintf(data,"%d",StateSet.Element_Num);
    f_write(file,data,strlen(data),&bw);
    f_write(file,",",1,&bw);
    f_write(file,"\n",1,&bw);

    for(int i=0;i<StateSet.Element_Num;i++)
    {
        f_write(file,"$A,",3,&bw);
        memset(data,0,sizeof data);
        sprintf(data,"%d",StateSet.Status_Order[i]);
        f_write(file,data,strlen(data),&bw);
        f_write(file,",",1,&bw);//Road_state
        switch(StateSet.Status_Order[i])
        {
            case HILL_NUM:
                break;
            case LAWN_NUM:
                break;
            case BUMPY_NUM:
                break;
            case BRIDGE_NUM:
                break;
            case SHARP_NUM:
                break;
            case WRAP_NUM:
                break;
            case S_SHAPE_NUM:
                memset(data,0,sizeof data);
                sprintf(data,"%d",StateSet.s_shape_data.Barrel_Num[StateSet.StatusOrder_Count[i]]);
                f_write(file,data,strlen(data),&bw);
                f_write(file,",",1,&bw);
                break;
        }
        f_write(file,"\n",1,&bw);
    }
    f_close(file);
}
void Preset_StateFlash_Read(Departure_Path Path)
{
    // 清除状态顺序数组的内容
    memset(StateSet.Status_Order, 0, sizeof(StateSet.Status_Order));
    // 定义一个字符数组，用于存储从文件中读取的状态数据
    char State_data[200];
    // 定义一个临时字符数组，用于存储文件中的临时数据
    char temp[100];
    // 定义一个无符号字符数组，用于存储索引信息
    u8 index[20];
    // 定义一个无符号字符数组，用于存储方向索引信息
    u8 Directionindex[5];
    // 初始化坡道、绕桶、S弯的计数器
    int hill_count = 0, wrap_count = 0, s_count = 0,bridge_count = 0,lawn_count = 0,bumpy_count = 0;
    // 根据路径方向打开对应的文件
    if (Path == Right)
        f_open(file, FATFSStateNode.RoadRInf, FA_READ | FA_OPEN_ALWAYS);  // 打开右侧路径文件
    else
        f_open(file, FATFSStateNode.RoadLInf, FA_READ | FA_OPEN_ALWAYS);  // 打开左侧路径文件
    // 读取文件中的方向文本行
    f_gets(temp, 200, file, 1);
    // 清除状态数据数组的内容
    memset(State_data, 0, sizeof(State_data));
    // 读取文件中的方向数字行
    f_gets(State_data, 200, file, 1);
    // 从状态数据中提取逗号分隔的方向索引
    Get_Comma(State_data, Directionindex);
    // 将方向数字转换为整数并存储到RecordNode的方向整数变量中
    RecordNode.DirectionInt = (int)string_to_double(State_data, Directionindex, 1);
    // 根据方向整数值设置RecordNode的方向枚举值
    switch (RecordNode.DirectionInt)
    {
        case 0: // 如果方向整数值为0，表示东方向
            RecordNode.direction = East;
            break;
        case 1: // 如果方向整数值为1，表示南方向
            RecordNode.direction = South;
            break;
        case 2: // 如果方向整数值为2，表示西方向
            RecordNode.direction = West;
            break;
        case 3: // 如果方向整数值为3，表示北方向
            RecordNode.direction = North;
            break;
        default: // 其他情况不处理
            break;
    }
    // 读取文件中的第一行文本行
    f_gets(temp, 200, file, 1);
    // 清除状态数据数组的内容
    memset(State_data, 0, sizeof(State_data));
    // 读取文件中的元素数量行
    f_gets(State_data, 200, file, 1);
    // 从状态数据中提取逗号分隔的索引
    Get_Comma(State_data, index);
    // 将元素数量转换为整数并存储到StateSet的元素数量变量中
    StateSet.Element_Num = (int)string_to_double(State_data, index, 1);
    // 遍历每个元素，读取并解析状态数据
    for (int i = 0; i < StateSet.Element_Num; i++)
    {
        // 清除状态数据数组的内容
        memset(State_data, 0, sizeof(State_data));

        // 读取文件中的状态数据行
        f_gets(State_data, 200, file, 1);

        // 从状态数据中提取逗号分隔的索引
        Get_Comma(State_data, index);

        // 将状态值转换为整数
        int state = (int)string_to_double(State_data, index, 1);

        // 根据状态值设置对应的状态顺序和计数信息
        switch (state)
        {   //case 0
            case HILL_NUM: // 如果状态值为0，表示坡道
                StateSet.Status_Order[i] = HILL_NUM; // 设置状态顺序为坡道
                StateSet.StatusOrder_Count[i] = hill_count; // 设置坡道计数
                hill_count++; // 增加坡道计数
                break;
            //case 1:
            case SHARP_NUM: // 如果状态值为1，表示急转弯
                StateSet.Status_Order[i] = SHARP_NUM; // 设置状态顺序为急转弯
                break;
            case WRAP_NUM: // 如果状态值为2，表示绕桶
                StateSet.Status_Order[i] = WRAP_NUM; // 设置状态顺序为绕桶
                StateSet.StatusOrder_Count[i] = wrap_count; // 设置绕桶计数
                wrap_count++; // 增加绕桶计数
                break;
            case S_SHAPE_NUM: // 如果状态值为3，表示S弯
                StateSet.Status_Order[i] = S_SHAPE_NUM; // 设置状态顺序为S弯
                StateSet.StatusOrder_Count[i] = s_count; // 设置S弯计数
                // 从状态数据中提取桶的数量信息
                StateSet.s_shape_data.Barrel_Num[s_count] = (int)string_to_double(State_data, index, 2);
                s_count++; // 增加S弯计数
                break;
            //bridge_count = 0,lawn_count = 0,bumpy_count = 0;
            case BUMPY_NUM: // 如果状态值为0，表示坡道
                StateSet.Status_Order[i] = BUMPY_NUM; // 设置状态顺序为坡道
                StateSet.StatusOrder_Count[i] = bumpy_count; // 设置坡道计数
                bumpy_count++; // 增加坡道计数
                break;
            case BRIDGE_NUM: // 如果状态值为0，表示坡道
                StateSet.Status_Order[i] = BRIDGE_NUM; // 设置状态顺序为坡道
                StateSet.StatusOrder_Count[i] = bridge_count; // 设置坡道计数
                bridge_count++; // 增加坡道计数
                break;
            case LAWN_NUM: // 如果状态值为0，表示坡道
                StateSet.Status_Order[i] =LAWN_NUM; // 设置状态顺序为坡道
                StateSet.StatusOrder_Count[i] = lawn_count; // 设置坡道计数
                lawn_count++; // 增加坡道计数
                break;
            default: // 其他状态值不处理
                break;
        }
    }

    // 将坡道、绕桶、S弯的计数结果存储到对应的结构体变量中
    StateSet.hill_data.Hill_Num = hill_count;
    StateSet.wrap_data.Wrap_Num = wrap_count;
    StateSet.s_shape_data.S_SHAPE_Num = s_count;
    StateSet.lawn_data.LAWN_Num = lawn_count;
    StateSet.bridge_data.BRIDGE_Num = bridge_count;
    StateSet.bumpy_data.BUMPY_Num = bumpy_count;
    // 关闭文件
    f_close(file);
}
void Preset_Clear(void)
{
    s_elecount=0;

    StateSet.hill_data.Hill_Num=1;
    StateSet.wrap_data.Wrap_Num=1;
    StateSet.s_shape_data.S_SHAPE_Num=1;
    StateSet.bridge_data.BRIDGE_Num = 1;
    StateSet.lawn_data.LAWN_Num = 1;
    StateSet.bumpy_data.BUMPY_Num = 1;
    StateSet.Element_Num=1;
    for(int i=0;i<5;i++)
        StateSet.s_shape_data.Barrel_Num[i]=5;
    StateSet.State_count=0;
    memset(StateSet.StatusOrder_Count,0,sizeof StateSet.StatusOrder_Count);
    memset(StateSet.Status_Order,0,sizeof StateSet.Status_Order);
}
